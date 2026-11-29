#include "core/TextTools.h"

#include <QTest>

class TestTextTools : public QObject {
    Q_OBJECT

  private slots:
    void charClassification() {
        QVERIFY(TextTools::isHiraganaChar(QChar(0x3042)));
        QVERIFY(!TextTools::isHiraganaChar(QChar(0x30A2)));
        QVERIFY(TextTools::isKatakanaChar(QChar(0x30A2)));
        QVERIFY(TextTools::isKanaChar(QChar(0x3042)));
        QVERIFY(TextTools::isKanaChar(QChar(0x30A2)));
        QVERIFY(TextTools::isKanjiChar(QString::fromUtf8("日")));
        QVERIFY(!TextTools::isKanjiChar(QString::fromUtf8("あ")));
        QVERIFY(TextTools::isRomaji(QStringLiteral("nihongo")));
        QVERIFY(!TextTools::isRomaji(QString::fromUtf8("日本語")));
    }

    void surrogateKanji() {
        const QString extB = TextTools::unicodeToSingleChar(0x20000);
        QCOMPARE(extB.size(), 2);
        QCOMPARE(TextTools::singleCharToUnicode(extB), 0x20000u);
        QVERIFY(TextTools::isKanjiChar(extB, 0));
        QVERIFY(TextTools::isKanji(extB));
        QCOMPARE(TextTools::singleCharToUnicode(QString()), 0u);
    }

    void hiraganaToKatakana() {
        QCOMPARE(TextTools::hiragana2Katakana(QString::fromUtf8("ひらがな")),
                 QString::fromUtf8("ヒラガナ"));
        QCOMPARE(TextTools::hiragana2Katakana(QString::fromUtf8("カタカナabc")),
                 QString::fromUtf8("カタカナabc"));
    }

    void romajiToKana() {
        QCOMPARE(TextTools::romajiToKana(QStringLiteral("nihongo")),
                 QString::fromUtf8("ニホンゴ"));
        QCOMPARE(TextTools::romajiToKana(QStringLiteral("NIHONGO")),
                 QString::fromUtf8("ニホンゴ"));
        QCOMPARE(TextTools::romajiToKana(QStringLiteral("kitte")), QString::fromUtf8("キッテ"));
        QCOMPARE(TextTools::romajiToKana(QStringLiteral("invalid123")), QString());
    }

    void escapeForRegexp() {
        QCOMPARE(TextTools::escapeForRegexp(QStringLiteral("a?b*")),
                 QStringLiteral("\\ba\\wb\\w*\\b"));
    }
};

QTEST_APPLESS_MAIN(TestTextTools)
#include "test_texttools.moc"
