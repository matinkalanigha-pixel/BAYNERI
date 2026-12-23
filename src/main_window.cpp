#include "main_window.h"

#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QShortcut>
#include <QSignalBlocker>
#include <QTimer>
#include <QVBoxLayout>

namespace bayneri {
namespace {

QFrame *createPanel(QWidget *parent = nullptr)
{
    auto *panel = new QFrame(parent);
    panel->setObjectName(QStringLiteral("panel"));
    panel->setFrameShape(QFrame::NoFrame);
    return panel;
}

QString modeLabel(const QString &status)
{
    const QString detectedPrefix = QStringLiteral("Detected:");
    const QString convertedPrefix = QStringLiteral("Converted:");

    if (status.startsWith(detectedPrefix))
        return status.mid(detectedPrefix.size()).trimmed().toUpper();
    if (status.startsWith(convertedPrefix))
        return status.mid(convertedPrefix.size()).trimmed().toUpper();
    return QStringLiteral("CHECK INPUT");
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("BAYNERI - Universal Binary Converter"));
    // Keep the initial window usable on common 1366x768 laptop displays.
    setMinimumSize(720, 560);
    resize(960, 680);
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

    auto *badge = new QLabel(QStringLiteral("●  MULTI-MODE CONVERTER"));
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

    auto *inputPanel = createPanel(this);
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

    inputEditor = new QPlainTextEdit();
    inputEditor->setObjectName(QStringLiteral("inputEditor"));
    inputEditor->setPlaceholderText(
        QStringLiteral("Enter text, binary, or a prefixed number..."));
    inputEditor->setMinimumHeight(180);

    inputLayout->addLayout(inputHeader);
    inputLayout->addWidget(inputEditor);

    auto *outputPanel = createPanel(this);
    auto *outputLayout = new QVBoxLayout(outputPanel);
    outputLayout->setContentsMargins(16, 14, 16, 16);
    outputLayout->setSpacing(10);

    auto *outputHeader = new QHBoxLayout();
    auto *outputLabel = new QLabel(QStringLiteral("02  /  OUTPUT"));
    outputLabel->setObjectName(QStringLiteral("panelTitle"));
    detectedModeLabel = new QLabel(QStringLiteral("WAITING FOR INPUT"));
    detectedModeLabel->setObjectName(QStringLiteral("modeBadge"));
    outputHeader->addWidget(outputLabel);
    outputHeader->addStretch();
    outputHeader->addWidget(detectedModeLabel);

    outputEditor = new QPlainTextEdit();
    outputEditor->setObjectName(QStringLiteral("outputEditor"));
    outputEditor->setReadOnly(true);
    outputEditor->setPlaceholderText(
        QStringLiteral("Your conversion result will appear here..."));
    outputEditor->setMinimumHeight(180);

    outputLayout->addLayout(outputHeader);
    outputLayout->addWidget(outputEditor);

    panelRow->addWidget(inputPanel, 1);
    panelRow->addWidget(outputPanel, 1);

    auto *toolbarPanel = createPanel(this);
    auto *toolbarLayout = new QVBoxLayout(toolbarPanel);
    toolbarLayout->setContentsMargins(16, 14, 16, 14);
    toolbarLayout->setSpacing(12);

    auto *formatRow = new QHBoxLayout();
    auto *modeLabelWidget = new QLabel(QStringLiteral("CONVERSION MODE"));
    modeLabelWidget->setObjectName(QStringLiteral("panelHint"));
    modeSelector = new QComboBox();
    modeSelector->setObjectName(QStringLiteral("modeSelector"));
    modeSelector->addItem(QStringLiteral("Auto Detect"));
    modeSelector->addItem(QStringLiteral("Text → Binary"));
    modeSelector->addItem(QStringLiteral("Binary → Text"));
    modeSelector->addItem(QStringLiteral("Number Conversion"));
    modeSelector->setMinimumWidth(190);

    auto *formatLabel = new QLabel(QStringLiteral("BINARY FORMAT"));
    formatLabel->setObjectName(QStringLiteral("panelHint"));
    formatSelector = new QComboBox();
    formatSelector->setObjectName(QStringLiteral("formatSelector"));
    formatSelector->addItem(QStringLiteral("8-bit groups"));
    formatSelector->addItem(QStringLiteral("One byte per line"));
    formatSelector->addItem(QStringLiteral("Continuous"));
    formatSelector->setMinimumWidth(180);
    formatRow->addWidget(modeLabelWidget);
    formatRow->addWidget(modeSelector);
    formatRow->addSpacing(16);
    formatRow->addWidget(formatLabel);
    formatRow->addWidget(formatSelector);
    formatRow->addStretch();

    auto *buttonRow = new QHBoxLayout();
    buttonRow->setSpacing(10);

    auto *convertButton = new QPushButton(QStringLiteral("CONVERT"));
    convertButton->setObjectName(QStringLiteral("convertButton"));
    convertButton->setMinimumHeight(46);

    reverseButton = new QPushButton(QStringLiteral("REVERSE  ⇄"));
    reverseButton->setObjectName(QStringLiteral("reverseButton"));
    reverseButton->setMinimumHeight(46);
    reverseButton->setEnabled(false);

    copyButton = new QPushButton(QStringLiteral("COPY OUTPUT"));
    copyButton->setObjectName(QStringLiteral("copyButton"));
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

    statisticsLabel = new QLabel();
    statisticsLabel->setObjectName(QStringLiteral("statistics"));

    auto *footer = new QHBoxLayout();
    statusLabel = new QLabel(QStringLiteral("Ready for conversion."));
    statusLabel->setObjectName(QStringLiteral("status"));
    statusLabel->setWordWrap(true);

    auto *shortcutHint = new QLabel(
        QStringLiteral("CTRL + ENTER  CONVERT     CTRL + L  CLEAR"));
    shortcutHint->setObjectName(QStringLiteral("shortcutHint"));

    footer->addWidget(statusLabel, 1);
    footer->addWidget(shortcutHint, 0, Qt::AlignRight | Qt::AlignVCenter);

    root->addLayout(header);
    root->addWidget(separator);
    root->addLayout(panelRow, 1);
    root->addWidget(toolbarPanel);
    root->addWidget(statisticsLabel);
    root->addLayout(footer);

    connect(inputEditor, &QPlainTextEdit::textChanged,
            this, &MainWindow::updateStatistics);
    connect(convertButton, &QPushButton::clicked,
            this, &MainWindow::convertInput);
    connect(reverseButton, &QPushButton::clicked,
            this, &MainWindow::reverseConversion);
    connect(copyButton, &QPushButton::clicked,
            this, &MainWindow::copyOutput);
    connect(clearButton, &QPushButton::clicked,
            this, &MainWindow::clearAll);
    // Coalesce bursts of combo-box changes. Only the final selected mode is
    // converted, avoiding stale/intermediate results during rapid switching.
    conversionTimer = new QTimer(this);
    conversionTimer->setSingleShot(true);
    conversionTimer->setInterval(90);
    connect(conversionTimer, &QTimer::timeout,
            this, &MainWindow::convertInput);

    connect(formatSelector, &QComboBox::currentIndexChanged,
            this, &MainWindow::scheduleConversion);
    connect(modeSelector, &QComboBox::currentIndexChanged,
            this, &MainWindow::scheduleConversion);

    auto *convertShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Return), this);
    connect(convertShortcut, &QShortcut::activated,
            this, &MainWindow::convertInput);

    auto *clearShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_L), this);
    connect(clearShortcut, &QShortcut::activated,
            this, &MainWindow::clearAll);

    auto *copyShortcut = new QShortcut(
        QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_C), this);
    connect(copyShortcut, &QShortcut::activated,
            this, &MainWindow::copyOutput);

    auto *reverseShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_R), this);
    connect(reverseShortcut, &QShortcut::activated,
            this, &MainWindow::reverseConversion);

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
        QPlainTextEdit#editor, QPlainTextEdit#inputEditor, QPlainTextEdit#outputEditor {
            background-color: #080E0A;
            border: 1px solid #203D29;
            border-radius: 9px;
            padding: 12px;
            color: #DCE9DF;
            selection-background-color: #176A32;
            font-size: 11px;
        }
        QPlainTextEdit#editor:focus,
        QPlainTextEdit#inputEditor:focus,
        QPlainTextEdit#outputEditor:focus {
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
        QPushButton#secondaryButton, QPushButton#reverseButton, QPushButton#copyButton {
            background-color: #101A13;
            border: 1px solid #2B5837;
            color: #B8D8C0;
        }
        QPushButton#secondaryButton:hover:enabled,
        QPushButton#reverseButton:hover:enabled,
        QPushButton#copyButton:hover:enabled {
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

void MainWindow::updateStatistics()
{
    const QString value = inputEditor->toPlainText();

    if (conversionTimer)
        conversionTimer->stop();

    // Never leave an old conversion available after the input has changed.
    // This also prevents Reverse/Copy from acting on stale output.
    outputEditor->clear();
    lastConversionReversible = false;
    reverseButton->setEnabled(false);
    copyButton->setEnabled(false);

    if (value.isEmpty()) {
        detectedModeLabel->setText(QStringLiteral("WAITING FOR INPUT"));
        statusLabel->setText(QStringLiteral("Ready for conversion."));
    } else {
        detectedModeLabel->setText(QStringLiteral("NOT CONVERTED"));
        statusLabel->setText(QStringLiteral("Input changed. Press CONVERT."));
    }

    const QByteArray utf8 = value.toUtf8();
    const qsizetype characterCount = value.toUcs4().size();
    QString bitInput;
    bitInput.reserve(value.size());
    bool binaryOnly = true;
    bool hasBinaryDigit = false;

    for (const QChar character : value) {
        if (character.isSpace())
            continue;
        if (character != QLatin1Char('0') && character != QLatin1Char('1')) {
            binaryOnly = false;
            break;
        }
        bitInput.append(character);
        hasBinaryDigit = true;
    }

    binaryOnly = binaryOnly && hasBinaryDigit;
    const qsizetype bitCount = binaryOnly
        ? bitInput.size()
        : static_cast<qsizetype>(utf8.size()) * 8;

    statisticsLabel->setText(
        QStringLiteral("%1 characters     %2 UTF-8 bytes     %3 bits")
            .arg(characterCount)
            .arg(utf8.size())
            .arg(bitCount));
}

void MainWindow::scheduleConversion()
{
    if (inputEditor->toPlainText().isEmpty())
        return;

    // Invalidate actions immediately so Copy/Reverse cannot use an old result
    // while a coalesced mode/format update is pending.
    outputEditor->clear();
    lastConversionReversible = false;
    reverseTargetMode = ConversionMode::AutoDetect;
    reverseButton->setEnabled(false);
    copyButton->setEnabled(false);
    detectedModeLabel->setText(QStringLiteral("CONVERSION PENDING"));
    statusLabel->setText(QStringLiteral("Updating conversion settings..."));
    conversionTimer->start();
}

void MainWindow::convertInput()
{
    if (conversionTimer)
        conversionTimer->stop();

    const auto format = static_cast<BinaryFormat>(formatSelector->currentIndex());
    const auto mode = static_cast<ConversionMode>(modeSelector->currentIndex());
    const ConversionResult result = BinaryConverterCore::convert(
        inputEditor->toPlainText(), format, mode);

    outputEditor->setPlainText(result.output);
    statusLabel->setText(result.status);
    detectedModeLabel->setText(modeLabel(result.status));

    reverseTargetMode = ConversionMode::AutoDetect;
    if (mode == ConversionMode::TextToBinary) {
        reverseTargetMode = ConversionMode::BinaryToText;
    } else if (mode == ConversionMode::BinaryToText) {
        reverseTargetMode = ConversionMode::TextToBinary;
    } else if (mode == ConversionMode::AutoDetect) {
        if (result.kind == InputKind::Text || result.kind == InputKind::ForcedText)
            reverseTargetMode = ConversionMode::BinaryToText;
        else if (result.kind == InputKind::Utf8BinaryText)
            reverseTargetMode = ConversionMode::TextToBinary;
    }

    lastConversionReversible = result.success && result.reversible
        && reverseTargetMode != ConversionMode::AutoDetect;
    reverseButton->setEnabled(lastConversionReversible);
    copyButton->setEnabled(result.success && !result.output.isEmpty());
}

void MainWindow::reverseConversion()
{
    if (!lastConversionReversible || outputEditor->toPlainText().isEmpty()) {
        statusLabel->setText(
            QStringLiteral("No reversible text/binary conversion is available."));
        return;
    }

    const QString reversedInput = outputEditor->toPlainText();
    const ConversionMode nextMode = reverseTargetMode;

    // Changing the mode normally schedules a debounced conversion. Block that
    // signal here because Reverse performs exactly one immediate conversion.
    {
        const QSignalBlocker blocker(modeSelector);
        modeSelector->setCurrentIndex(static_cast<int>(nextMode));
    }

    inputEditor->setPlainText(reversedInput);
    convertInput();

    if (lastConversionReversible)
        statusLabel->setText(QStringLiteral("Reverse conversion completed."));
}

void MainWindow::copyOutput()
{
    if (outputEditor->toPlainText().isEmpty()) {
        statusLabel->setText(QStringLiteral("There is no output to copy."));
        return;
    }

    QApplication::clipboard()->setText(outputEditor->toPlainText());
    statusLabel->setText(QStringLiteral("Output copied to clipboard."));
}

void MainWindow::clearAll()
{
    inputEditor->clear();
    outputEditor->clear();
    lastConversionReversible = false;
    reverseButton->setEnabled(false);
    copyButton->setEnabled(false);
    detectedModeLabel->setText(QStringLiteral("WAITING FOR INPUT"));
    statusLabel->setText(QStringLiteral("Ready for conversion."));
}

} // namespace bayneri
