#include "sqlite/Connection.h"
#include "sqlite/Query.h"
#include "sqlite/SQLite.h"

#include <QTest>

class TestSQLiteExt : public QObject {
    Q_OBJECT

  private slots:
    void initTestCase() { sqlite3ext_init(); }

    void ftsCompressRoundtrip() {
        SQLite::Connection conn;
        QVERIFY(conn.connect(QStringLiteral(":memory:")));

        SQLite::Query q(&conn);
        const QString input = QString::fromUtf8("hello 日本語 world");
        QVERIFY(q.prepare(QStringLiteral("SELECT ftsuncompress(ftscompress(?))")));
        QVERIFY(q.bindValue(input));
        QVERIFY(q.exec());
        QVERIFY(q.next());
        QCOMPARE(q.valueString(0), input);
    }

    void uniqueCountEmptyAndValues() {
        SQLite::Connection conn;
        QVERIFY(conn.connect(QStringLiteral(":memory:")));
        QVERIFY(conn.exec(QStringLiteral("CREATE TABLE t(v INT)")));

        SQLite::Query q(&conn);
        QVERIFY(q.exec(QStringLiteral("SELECT uniquecount(v) FROM t")));
        QVERIFY(q.next());
        QCOMPARE(q.valueInt(0), 0);
        q.clear();

        QVERIFY(conn.exec(QStringLiteral("INSERT INTO t VALUES (1), (2), (2), (3), (NULL)")));
        QVERIFY(q.exec(QStringLiteral("SELECT uniquecount(v) FROM t")));
        QVERIFY(q.next());
        QCOMPARE(q.valueInt(0), 3);
    }

    void biasedRandomClamp() {
        SQLite::Connection conn;
        QVERIFY(conn.connect(QStringLiteral(":memory:")));

        SQLite::Query q(&conn);
        QVERIFY(q.exec(QStringLiteral("SELECT biased_random(0), biased_random(100), "
                                      "biased_random(101), biased_random(-50)")));
        QVERIFY(q.next());
        QVERIFY(q.valueInt(0) >= 0 && q.valueInt(0) <= 100);
        QCOMPARE(q.valueInt(1), 0);
        QCOMPARE(q.valueInt(2), 0);
        QVERIFY(q.valueInt(3) >= 0 && q.valueInt(3) <= 100);
    }

    void regexpHiraganaKatakana() {
        SQLite::Connection conn;
        QVERIFY(conn.connect(QStringLiteral(":memory:")));

        SQLite::Query q(&conn);
        QVERIFY(q.exec(QString::fromUtf8("SELECT 'ヒラガナ' REGEXP 'ひらがな', "
                                         "'カタカナ' REGEXP 'ちがう'")));
        QVERIFY(q.next());
        QCOMPARE(q.valueInt(0), 1);
        QCOMPARE(q.valueInt(1), 0);
    }

    void katakanaTokenizer() {
        SQLite::Connection conn;
        QVERIFY(conn.connect(QStringLiteral(":memory:")));
        QVERIFY(conn.exec(
            QStringLiteral("CREATE VIRTUAL TABLE fts USING fts4(reading, TOKENIZE katakana)")));
        QVERIFY(conn.exec(QString::fromUtf8("INSERT INTO fts VALUES ('にほんご')")));

        SQLite::Query q(&conn);
        QVERIFY(q.exec(QString::fromUtf8("SELECT reading FROM fts WHERE reading MATCH 'ニホンゴ'")));
        QVERIFY(q.next());
        QCOMPARE(q.valueString(0), QString::fromUtf8("にほんご"));
    }
};

QTEST_APPLESS_MAIN(TestSQLiteExt)
#include "test_sqliteext.moc"
