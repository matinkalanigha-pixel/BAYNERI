#include "main_window.h"

#include <QComboBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTest>

using bayneri::MainWindow;

class MainWindowTests final : public QObject {
    Q_OBJECT

private slots:
    void reverseTextToBinaryAndBack()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));
        auto *convert = window.findChild<QPushButton *>(QStringLiteral("convertButton"));
        auto *reverse = window.findChild<QPushButton *>(QStringLiteral("reverseButton"));

        QVERIFY(input && output && mode && convert && reverse);
        const QString original = QString::fromUtf8("سلام می\u200Cتواند درست برگردد.");
        mode->setCurrentIndex(1); // Text -> Binary
        input->setPlainText(original);
        convert->click();

        const QString binary = output->toPlainText();
        QVERIFY(!binary.isEmpty());
        QVERIFY(reverse->isEnabled());

        reverse->click();
        QCOMPARE(mode->currentIndex(), 2); // Binary -> Text
        QCOMPARE(input->toPlainText(), binary);
        QCOMPARE(output->toPlainText(), original);
        QVERIFY(reverse->isEnabled());

        reverse->click();
        QCOMPARE(mode->currentIndex(), 1); // Text -> Binary again
        QCOMPARE(input->toPlainText(), original);
        QCOMPARE(output->toPlainText(), binary);
    }

    void reverseAutoDetectedText()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *convert = window.findChild<QPushButton *>(QStringLiteral("convertButton"));
        auto *reverse = window.findChild<QPushButton *>(QStringLiteral("reverseButton"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));

        QVERIFY(input && output && convert && reverse && mode);
        const QString original = QString::fromUtf8("متن فارسی با نیم\u200Cفاصله");
        input->setPlainText(original);
        convert->click();
        const QString binary = output->toPlainText();
        QVERIFY(!binary.isEmpty());

        reverse->click();
        QCOMPARE(mode->currentIndex(), 2);
        QCOMPARE(output->toPlainText(), original);
    }

    void rapidModeChangesUseFinalSelection()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));
        QVERIFY(input && output && mode);

        input->setPlainText(QStringLiteral("Hello"));
        mode->setCurrentIndex(1);
        mode->setCurrentIndex(2);
        mode->setCurrentIndex(1); // Final selection must win.
        QTest::qWait(160);

        const auto expected = bayneri::BinaryConverterCore::convert(
            QStringLiteral("Hello"), bayneri::BinaryFormat::GroupedBytes,
            bayneri::ConversionMode::TextToBinary);
        QCOMPARE(output->toPlainText(), expected.output);
        QVERIFY(!output->toPlainText().isEmpty());
    }

    void reverseAutoDetectedBinary()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *convert = window.findChild<QPushButton *>(QStringLiteral("convertButton"));
        auto *reverse = window.findChild<QPushButton *>(QStringLiteral("reverseButton"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));

        QVERIFY(input && output && convert && reverse && mode);
        input->setPlainText(QStringLiteral("01000001"));
        convert->click();
        QCOMPARE(output->toPlainText(), QStringLiteral("A"));
        QVERIFY(reverse->isEnabled());

        reverse->click();
        QCOMPARE(mode->currentIndex(), 1); // Text -> Binary
        QCOMPARE(input->toPlainText(), QStringLiteral("A"));
        QCOMPARE(output->toPlainText(), QStringLiteral("01000001"));
    }

    void rapidFormatChangesUseFinalSelection()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));
        auto *format = window.findChild<QComboBox *>(QStringLiteral("formatSelector"));
        QVERIFY(input && output && mode && format);

        input->setPlainText(QStringLiteral("AB"));
        mode->setCurrentIndex(1);
        format->setCurrentIndex(1);
        format->setCurrentIndex(2);
        format->setCurrentIndex(0); // Final selection: grouped bytes.
        QTest::qWait(160);

        const auto expected = bayneri::BinaryConverterCore::convert(
            QStringLiteral("AB"), bayneri::BinaryFormat::GroupedBytes,
            bayneri::ConversionMode::TextToBinary);
        QCOMPARE(output->toPlainText(), expected.output);
    }

    void editingInputCancelsPendingConversion()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *mode = window.findChild<QComboBox *>(QStringLiteral("modeSelector"));
        QVERIFY(input && output && mode);

        input->setPlainText(QStringLiteral("Before"));
        mode->setCurrentIndex(1); // Starts a debounced conversion.
        input->setPlainText(QStringLiteral("After")); // Must cancel the pending result.
        QTest::qWait(160);
        QVERIFY(output->toPlainText().isEmpty());
    }

    void changingInputInvalidatesOldActions()
    {
        MainWindow window;
        auto *input = window.findChild<QPlainTextEdit *>(QStringLiteral("inputEditor"));
        auto *output = window.findChild<QPlainTextEdit *>(QStringLiteral("outputEditor"));
        auto *convert = window.findChild<QPushButton *>(QStringLiteral("convertButton"));
        auto *copy = window.findChild<QPushButton *>(QStringLiteral("copyButton"));
        auto *reverse = window.findChild<QPushButton *>(QStringLiteral("reverseButton"));

        QVERIFY(input && output && convert && copy && reverse);
        input->setPlainText(QStringLiteral("Hello"));
        convert->click();
        QVERIFY(!output->toPlainText().isEmpty());
        QVERIFY(copy->isEnabled());

        input->setPlainText(QStringLiteral("Changed input"));
        QVERIFY(output->toPlainText().isEmpty());
        QVERIFY(!copy->isEnabled());
        QVERIFY(!reverse->isEnabled());
    }
};

QTEST_MAIN(MainWindowTests)
#include "test_main_window.moc"
