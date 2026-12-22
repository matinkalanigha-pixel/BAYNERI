#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QClipboard>
#include <QRegularExpression>
#include <QFont>
#include <QByteArray>
#include <QComboBox>
#include <QStringDecoder>
#include <QStringList>
#include <QFrame>
#include <QShortcut>
#include <QKeySequence>
#include <QSizePolicy>
#include <charconv>
#include <cstdint>
#include <system_error>

class BinaryConverterCore
{
private:
    static QString formatBits(const QString &bits, int format)
    {
        if (format == 2)
            return bits;

        QStringList groups;
        for (qsizetype i = 0; i < bits.size(); i += 8)
            groups.append(bits.mid(i, 8));

        return groups.join(format == 1 ? QStringLiteral("\n") : QStringLiteral(" "));
    }

    static bool parseNumber(const QString &digits, int base, quint64 &value)
    {
        if (digits.isEmpty())
            return false;

        const QByteArray data = digits.toLatin1();
        if (data.size() != digits.size())
            return false;

        quint64 parsed = 0;
        const char *begin = data.constData();
        const char *end = begin + data.size();
        const auto result = std::from_chars(begin, end, parsed, base);

        if (result.ec != std::errc{} || result.ptr != end)
            return false;

        value = parsed;
        return true;
    }

    static QString numberSummary(quint64 value, int format, const QString &detected)
    {
        const QString binary = QString::number(value, 2);
        const QString decimal = QString::number(value, 10);
        const QString octal = QString::number(value, 8);
        const QString hexadecimal = QString::number(value, 16).toUpper();

        return QStringLiteral("Detected: %1\n\nBinary: 0b%2\nDecimal: 0d%3\nOctal: 0o%4\nHexadecimal: 0x%5")
            .arg(detected)
            .arg(formatBits(binary, format))
            .arg(decimal)
            .arg(octal)
            .arg(hexadecimal);
    }

    static bool isReadableText(const QString &text)
    {
        if (text.isEmpty())
            return false;

        for (qsizetype i = 0; i < text.size(); ++i)
        {
            const QChar character = text.at(i);

            if (character.isHighSurrogate() && i + 1 < text.size()
                && text.at(i + 1).isLowSurrogate())
            {
                ++i;
                continue;
            }

            if (!character.isPrint() && !character.isSpace())
                return false;
        }

        return true;
    }

    static bool decodeUtf8(const QByteArray &bytes, QString &text)
    {
        QStringDecoder decoder(QStringDecoder::Utf8);
        text = decoder(bytes);
        return !decoder.hasError() && isReadableText(text);
    }

    static QString encodeText(const QString &text, int format)
    {
        const QByteArray bytes = text.toUtf8();
        QString bits;
        bits.reserve(bytes.size() * 8);

        for (unsigned char byte : bytes)
        {
            for (int bit = 7; bit >= 0; --bit)
                bits += ((byte >> bit) & 1) ? QLatin1Char('1') : QLatin1Char('0');
        }

        return formatBits(bits, format);
    }

    static bool parseExplicitNumber(const QString &source, quint64 &value, QString &detected)
    {
        const QString lower = source.toLower();
        QString digits;
        int base = 10;

        if (lower.startsWith(QStringLiteral("0b")))
        {
            digits = source.mid(2);
            base = 2;
            detected = QStringLiteral("Binary number");
        }
        else if (lower.startsWith(QStringLiteral("0x")))
        {
            digits = source.mid(2);
            base = 16;
            detected = QStringLiteral("Hexadecimal number");
        }
        else if (lower.startsWith(QStringLiteral("0o")))
        {
            digits = source.mid(2);
            base = 8;
            detected = QStringLiteral("Octal number");
        }
        else if (lower.startsWith(QStringLiteral("0d")))
        {
            digits = source.mid(2);
            base = 10;
            detected = QStringLiteral("Decimal number");
        }
        else if (lower.startsWith(QStringLiteral("bin:")))
        {
            digits = source.mid(4);
            base = 2;
            detected = QStringLiteral("Binary number");
        }
        else if (lower.startsWith(QStringLiteral("hex:")))
        {
            digits = source.mid(4);
            base = 16;
            detected = QStringLiteral("Hexadecimal number");
        }
        else if (lower.startsWith(QStringLiteral("oct:")))
        {
            digits = source.mid(4);
            base = 8;
            detected = QStringLiteral("Octal number");
        }
        else if (lower.startsWith(QStringLiteral("dec:")))
        {
            digits = source.mid(4);
            base = 10;
            detected = QStringLiteral("Decimal number");
        }
        else
        {
            return false;
        }

        digits.remove(QRegularExpression(QStringLiteral("\\s")));
        if (!parseNumber(digits, base, value))
        {
            detected = QStringLiteral("Invalid number for the selected base.");
            return false;
        }

        return true;
    }

    static bool hasNumericPrefix(const QString &source)
    {
        const QString lower = source.toLower();
        return lower.startsWith(QStringLiteral("0b"))
            || lower.startsWith(QStringLiteral("0x"))
            || lower.startsWith(QStringLiteral("0o"))
            || lower.startsWith(QStringLiteral("0d"))
            || lower.startsWith(QStringLiteral("bin:"))
            || lower.startsWith(QStringLiteral("hex:"))
            || lower.startsWith(QStringLiteral("oct:"))
            || lower.startsWith(QStringLiteral("dec:"));
    }

public:
    static QString convert(const QString &input, int format, QString &status)
    {
        const QString trimmedSource = input.trimmed();

        if (trimmedSource.isEmpty())
        {
            status = QStringLiteral("Input is empty.");
            return {};
        }

        if (trimmedSource.startsWith(QStringLiteral("text:"), Qt::CaseInsensitive))
        {
            const QString forcedText = trimmedSource.mid(5);
            if (forcedText.isEmpty())
            {
                status = QStringLiteral("Text input is empty.");
                return {};
            }

            status = QStringLiteral("Detected: Text (forced)");
            return encodeText(forcedText, format);
        }

        quint64 numericValue = 0;
        QString detected;
        if (parseExplicitNumber(trimmedSource, numericValue, detected))
        {
            status = QStringLiteral("Detected: %1").arg(detected);
            return numberSummary(numericValue, format, detected);
        }

        if (hasNumericPrefix(trimmedSource))
        {
            status = detected;
            return {};
        }

        QString compact = trimmedSource;
        compact.remove(QRegularExpression(QStringLiteral("\\s")));

        bool onlyBinaryDigits = !compact.isEmpty();
        for (const QChar character : compact)
        {
            if (character != QLatin1Char('0') && character != QLatin1Char('1'))
            {
                onlyBinaryDigits = false;
                break;
            }
        }

        if (onlyBinaryDigits)
        {
            if (compact.size() % 8 == 0)
            {
                QByteArray bytes;
                bytes.reserve(compact.size() / 8);

                for (qsizetype i = 0; i < compact.size(); i += 8)
                {
                    unsigned char value = 0;
                    for (qsizetype j = 0; j < 8; ++j)
                    {
                        value <<= 1;
                        if (compact.at(i + j) == QLatin1Char('1'))
                            value |= 1;
                    }
                    bytes.append(static_cast<char>(value));
                }

                QString decoded;
                if (decodeUtf8(bytes, decoded))
                {
                    status = QStringLiteral("Detected: UTF-8 binary text");
                    return decoded;
                }
            }

            if (parseNumber(compact, 2, numericValue))
            {
                status = QStringLiteral("Detected: Binary number");
                return numberSummary(numericValue, format, QStringLiteral("Binary number"));
            }
        }

        status = QStringLiteral("Detected: Text");
        return encodeText(input, format);
    }
};

class BinaryConverter : public QWidget
{
private:
    QPlainTextEdit *input;
    QPlainTextEdit *output;
    QComboBox *formatSelector;
    QPushButton *convertButton;
    QPushButton *reverseButton;
    QLabel *statistics;
    QLabel *status;
    QLabel *detectedMode;
    bool lastConversionReversible = false;

    static QFrame *createPanel()
    {
        auto *panel = new QFrame();
        panel->setObjectName(QStringLiteral("panel"));
        panel->setFrameShape(QFrame::NoFrame);
        return panel;
    }

    void updateStatistics()
    {
        const QString value = input->toPlainText();
        const QByteArray utf8 = value.toUtf8();
        const QList<uint> codepoints = value.toUcs4();

        QString compact = value;
        compact.remove(QRegularExpression(QStringLiteral("\\s")));
        bool binaryOnly = !compact.isEmpty();
        for (const QChar character : compact)
        {
            if (character != QLatin1Char('0') && character != QLatin1Char('1'))
            {
                binaryOnly = false;
                break;
            }
        }

        const qsizetype bitCount = binaryOnly ? compact.size() : utf8.size() * 8;
        statistics->setText(
            QStringLiteral("%1 characters     %2 UTF-8 bytes     %3 bits")
                .arg(codepoints.size())
                .arg(utf8.size())
                .arg(bitCount)
        );
    }

    void convertInput()
    {
        QString resultStatus;
        const QString result = BinaryConverterCore::convert(
            input->toPlainText(), formatSelector->currentIndex(), resultStatus
        );

        output->setPlainText(result);
        status->setText(resultStatus);
        detectedMode->setText(resultStatus.startsWith(QStringLiteral("Detected:"))
            ? resultStatus.section(QLatin1Char(':'), 1).trimmed().toUpper()
            : QStringLiteral("CHECK INPUT"));

        lastConversionReversible = !result.isEmpty()
            && (resultStatus == QStringLiteral("Detected: Text")
                || resultStatus == QStringLiteral("Detected: Text (forced)")
                || resultStatus == QStringLiteral("Detected: UTF-8 binary text"));

        reverseButton->setEnabled(lastConversionReversible);
        copyButtonState(result.isEmpty());
    }

    void copyButtonState(bool empty)
    {
        copyButton->setEnabled(!empty);
    }

    void reverseConversion()
    {
        if (!lastConversionReversible || output->toPlainText().isEmpty())
        {
            status->setText(QStringLiteral("No reversible text/binary conversion is available."));
            return;
        }

        input->setPlainText(output->toPlainText());
        convertInput();

        if (lastConversionReversible)
            status->setText(QStringLiteral("Reverse conversion completed."));
    }

    void copyOutput()
    {
        if (output->toPlainText().isEmpty())
        {
            status->setText(QStringLiteral("There is no output to copy."));
            return;
        }

        QApplication::clipboard()->setText(output->toPlainText());
        status->setText(QStringLiteral("Output copied to clipboard."));
    }

    void clearAll()
    {
        input->clear();
        output->clear();
        lastConversionReversible = false;
        reverseButton->setEnabled(false);
        copyButton->setEnabled(false);
        detectedMode->setText(QStringLiteral("WAITING FOR INPUT"));
        status->setText(QStringLiteral("Ready for automatic detection."));
    }

public:
    QPushButton *copyButton;

    explicit BinaryConverter(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setWindowTitle(QStringLiteral("BAYNERI - Universal Binary Converter"));
        setMinimumSize(780, 650);
        resize(1020, 740);
        QApplication::setFont(QFont(QStringLiteral("Noto Sans"), 10));

        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(26, 22, 26, 20);
        root->setSpacing(16);

        auto *header = new QHBoxLayout();
        auto *brandLayout = new QVBoxLayout();
        brandLayout->setSpacing(2);

        auto *title = new QLabel(QStringLiteral("BAYNERI"));
        title->setObjectName(QStringLiteral("title"));

        auto *subtitle = new QLabel(QStringLiteral("UNIVERSAL BINARY CONVERTER"));
        subtitle->setObjectName(QStringLiteral("subtitle"));

        brandLayout->addWidget(title);
        brandLayout->addWidget(subtitle);

        auto *badge = new QLabel(QStringLiteral("●  SMART AUTO DETECTION"));
        badge->setObjectName(QStringLiteral("badge"));
        badge->setAlignment(Qt::AlignCenter);

        header->addLayout(brandLayout);
        header->addStretch();
        header->addWidget(badge, 0, Qt::AlignVCenter);

        auto *separator = new QFrame();
        separator->setObjectName(QStringLiteral("separator"));
        separator->setFrameShape(QFrame::HLine);

        auto *panelRow = new QHBoxLayout();
        panelRow->setSpacing(14);

        auto *inputPanel = createPanel();
        auto *inputLayout = new QVBoxLayout(inputPanel);
        inputLayout->setContentsMargins(16, 14, 16, 16);
        inputLayout->setSpacing(10);

        auto *inputHeader = new QHBoxLayout();
        auto *inputLabel = new QLabel(QStringLiteral("01  /  INPUT"));
        inputLabel->setObjectName(QStringLiteral("panelTitle"));
        auto *inputHint = new QLabel(QStringLiteral("PASTE OR TYPE"));
        inputHint->setObjectName(QStringLiteral("panelHint"));
        inputHeader->addWidget(inputLabel);
        inputHeader->addStretch();
        inputHeader->addWidget(inputHint);

        input = new QPlainTextEdit();
        input->setObjectName(QStringLiteral("editor"));
        input->setPlaceholderText(QStringLiteral("Enter text, binary, or a prefixed number..."));
        input->setMinimumHeight(230);

        inputLayout->addLayout(inputHeader);
        inputLayout->addWidget(input);

        auto *outputPanel = createPanel();
        auto *outputLayout = new QVBoxLayout(outputPanel);
        outputLayout->setContentsMargins(16, 14, 16, 16);
        outputLayout->setSpacing(10);

        auto *outputHeader = new QHBoxLayout();
        auto *outputLabel = new QLabel(QStringLiteral("02  /  OUTPUT"));
        outputLabel->setObjectName(QStringLiteral("panelTitle"));
        detectedMode = new QLabel(QStringLiteral("WAITING FOR INPUT"));
        detectedMode->setObjectName(QStringLiteral("modeBadge"));
        outputHeader->addWidget(outputLabel);
        outputHeader->addStretch();
        outputHeader->addWidget(detectedMode);

        output = new QPlainTextEdit();
        output->setObjectName(QStringLiteral("editor"));
        output->setReadOnly(true);
        output->setPlaceholderText(QStringLiteral("Your conversion result will appear here..."));
        output->setMinimumHeight(230);

        outputLayout->addLayout(outputHeader);
        outputLayout->addWidget(output);

        panelRow->addWidget(inputPanel, 1);
        panelRow->addWidget(outputPanel, 1);

        auto *toolbarPanel = createPanel();
        auto *toolbarLayout = new QVBoxLayout(toolbarPanel);
        toolbarLayout->setContentsMargins(16, 14, 16, 14);
        toolbarLayout->setSpacing(12);

        auto *formatRow = new QHBoxLayout();
        auto *formatLabel = new QLabel(QStringLiteral("BINARY FORMAT"));
        formatLabel->setObjectName(QStringLiteral("panelHint"));

        formatSelector = new QComboBox();
        formatSelector->addItem(QStringLiteral("8-bit groups"));
        formatSelector->addItem(QStringLiteral("One byte per line"));
        formatSelector->addItem(QStringLiteral("Continuous"));
        formatSelector->setMinimumWidth(180);

        formatRow->addWidget(formatLabel);
        formatRow->addWidget(formatSelector);
        formatRow->addStretch();

        auto *buttonRow = new QHBoxLayout();
        buttonRow->setSpacing(10);

        convertButton = new QPushButton(QStringLiteral("AUTO CONVERT"));
        convertButton->setObjectName(QStringLiteral("primaryButton"));
        convertButton->setMinimumHeight(46);

        reverseButton = new QPushButton(QStringLiteral("REVERSE  ⇄"));
        reverseButton->setObjectName(QStringLiteral("secondaryButton"));
        reverseButton->setMinimumHeight(46);
        reverseButton->setEnabled(false);

        copyButton = new QPushButton(QStringLiteral("COPY OUTPUT"));
        copyButton->setObjectName(QStringLiteral("secondaryButton"));
        copyButton->setMinimumHeight(46);
        copyButton->setEnabled(false);

        auto *clearButton = new QPushButton(QStringLiteral("CLEAR ALL"));
        clearButton->setObjectName(QStringLiteral("quietButton"));
        clearButton->setMinimumHeight(46);

        buttonRow->addWidget(convertButton, 2);
        buttonRow->addWidget(reverseButton, 1);
        buttonRow->addWidget(copyButton, 1);
        buttonRow->addWidget(clearButton, 1);

        toolbarLayout->addLayout(formatRow);
        toolbarLayout->addLayout(buttonRow);

        statistics = new QLabel();
        statistics->setObjectName(QStringLiteral("statistics"));

        auto *footer = new QHBoxLayout();
        status = new QLabel(QStringLiteral("Ready for automatic detection."));
        status->setObjectName(QStringLiteral("status"));
        status->setWordWrap(true);

        auto *shortcutHint = new QLabel(QStringLiteral("CTRL + ENTER  CONVERT     CTRL + L  CLEAR"));
        shortcutHint->setObjectName(QStringLiteral("shortcutHint"));

        footer->addWidget(status, 1);
        footer->addWidget(shortcutHint, 0, Qt::AlignRight | Qt::AlignVCenter);

        root->addLayout(header);
        root->addWidget(separator);
        root->addLayout(panelRow, 1);
        root->addWidget(toolbarPanel);
        root->addWidget(statistics);
        root->addLayout(footer);

        connect(input, &QPlainTextEdit::textChanged,
                this, &BinaryConverter::updateStatistics);
        connect(convertButton, &QPushButton::clicked,
                this, &BinaryConverter::convertInput);
        connect(reverseButton, &QPushButton::clicked,
                this, &BinaryConverter::reverseConversion);
        connect(copyButton, &QPushButton::clicked,
                this, &BinaryConverter::copyOutput);
        connect(clearButton, &QPushButton::clicked,
                this, &BinaryConverter::clearAll);
        connect(formatSelector, &QComboBox::currentIndexChanged,
                this, [this](int) {
            if (!input->toPlainText().isEmpty())
                convertInput();
        });

        auto *convertShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Return), this);
        connect(convertShortcut, &QShortcut::activated,
                this, &BinaryConverter::convertInput);

        auto *clearShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_L), this);
        connect(clearShortcut, &QShortcut::activated,
                this, &BinaryConverter::clearAll);

        auto *copyShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_C), this);
        connect(copyShortcut, &QShortcut::activated,
                this, &BinaryConverter::copyOutput);

        auto *reverseShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_R), this);
        connect(reverseShortcut, &QShortcut::activated,
                this, &BinaryConverter::reverseConversion);

        setStyleSheet(R"(
            QWidget {
                background-color: #070B08;
                color: #DCE9DF;
            }
            QLabel#title {
                color: #43FF7A;
                font-size: 32px;
                font-weight: 800;
                letter-spacing: 2px;
            }
            QLabel#subtitle {
                color: #75917C;
                font-size: 10px;
                letter-spacing: 2px;
            }
            QLabel#badge, QLabel#modeBadge {
                color: #48F77B;
                background-color: #102116;
                border: 1px solid #285A36;
                border-radius: 10px;
                padding: 8px 11px;
                font-size: 9px;
                font-weight: bold;
            }
            QFrame#separator {
                color: #1E3826;
                max-height: 1px;
            }
            QFrame#panel {
                background-color: #0D130F;
                border: 1px solid #1C3B27;
                border-radius: 13px;
            }
            QLabel#panelTitle {
                color: #4AFF80;
                font-size: 11px;
                font-weight: bold;
                letter-spacing: 1px;
            }
            QLabel#panelHint, QLabel#shortcutHint {
                color: #6D8874;
                font-size: 9px;
                letter-spacing: 1px;
            }
            QPlainTextEdit#editor {
                background-color: #080E0A;
                border: 1px solid #203D29;
                border-radius: 9px;
                padding: 12px;
                color: #DCE9DF;
                selection-background-color: #176A32;
                font-size: 11px;
            }
            QPlainTextEdit#editor:focus {
                border: 1px solid #39E96D;
            }
            QComboBox {
                background-color: #101A13;
                border: 1px solid #285235;
                border-radius: 7px;
                padding: 8px 10px;
                color: #C7DCCB;
                min-height: 20px;
            }
            QComboBox:hover {
                border: 1px solid #43FF7A;
            }
            QComboBox QAbstractItemView {
                background-color: #101A13;
                color: #DCE9DF;
                border: 1px solid #285235;
                selection-background-color: #174D29;
            }
            QPushButton {
                border-radius: 8px;
                padding: 10px 13px;
                font-size: 10px;
                font-weight: bold;
            }
            QPushButton#primaryButton {
                background-color: #143D22;
                border: 1px solid #43FF7A;
                color: #62FF8F;
            }
            QPushButton#primaryButton:hover {
                background-color: #1B552D;
            }
            QPushButton#secondaryButton {
                background-color: #101A13;
                border: 1px solid #2B5837;
                color: #B8D8C0;
            }
            QPushButton#secondaryButton:hover:enabled {
                border: 1px solid #43FF7A;
                color: #43FF7A;
            }
            QPushButton#quietButton {
                background-color: #111612;
                border: 1px solid #26382B;
                color: #91A696;
            }
            QPushButton#quietButton:hover {
                border: 1px solid #58745F;
                color: #DCE9DF;
            }
            QPushButton:disabled {
                background-color: #0B100C;
                border: 1px solid #1A291E;
                color: #4D6252;
            }
            QLabel#statistics {
                color: #8AA995;
                font-size: 10px;
                padding: 2px 3px;
            }
            QLabel#status {
                color: #91B39A;
                font-size: 10px;
            }
        )");

        updateStatistics();
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    BinaryConverter window;
    window.show();
    return app.exec();
}
