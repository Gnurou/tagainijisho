#include "core/SearchCommand.h"

#include <QTest>

class TestSearchCommand : public QObject {
    Q_OBJECT

  private slots:
    void simpleCommand() {
        const SearchCommand cmd = SearchCommand::fromString(QStringLiteral(":jlpt=3"));
        QVERIFY(cmd.isValid());
        QCOMPARE(cmd.command(), QStringLiteral("jlpt"));
        QCOMPARE(cmd.args(), QStringList{QStringLiteral("3")});
    }

    void commandWithoutArgs() {
        const SearchCommand cmd = SearchCommand::fromString(QStringLiteral(":study"));
        QVERIFY(cmd.isValid());
        QCOMPARE(cmd.command(), QStringLiteral("study"));
        QVERIFY(cmd.args().isEmpty());
    }

    void multipleArgs() {
        const SearchCommand ascii = SearchCommand::fromString(QStringLiteral(":tag=food,verb"));
        QVERIFY(ascii.isValid());
        QCOMPARE(ascii.command(), QStringLiteral("tag"));
        QCOMPARE(ascii.args(), (QStringList{QStringLiteral("food"), QStringLiteral("verb")}));

        const SearchCommand jp = SearchCommand::fromString(QString::fromUtf8(":tag=あ、い"));
        QVERIFY(jp.isValid());
        QCOMPARE(jp.args(), (QStringList{QString::fromUtf8("あ"), QString::fromUtf8("い")}));
    }

    void quotedArg() {
        const SearchCommand cmd =
            SearchCommand::fromString(QStringLiteral(":note=\"hello world\""));
        QVERIFY(cmd.isValid());
        QCOMPARE(cmd.command(), QStringLiteral("note"));
        QCOMPARE(cmd.args(), QStringList{QStringLiteral("hello world")});
    }

    void invalidCommand() {
        const SearchCommand cmd = SearchCommand::fromString(QStringLiteral("notacommand"));
        QVERIFY(!cmd.isValid());
        QCOMPARE(cmd, SearchCommand::invalid());
    }
};

QTEST_APPLESS_MAIN(TestSearchCommand)
#include "test_searchcommand.moc"
