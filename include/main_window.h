#ifndef BAYNERI_MAIN_WINDOW_H
#define BAYNERI_MAIN_WINDOW_H

#include "binary_converter_core.h"

#include <QWidget>

class QComboBox;
class QLabel;
class QPlainTextEdit;
class QPushButton;
class QTimer;

namespace bayneri {

class MainWindow final : public QWidget {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QPlainTextEdit *inputEditor = nullptr;
    QPlainTextEdit *outputEditor = nullptr;
    QComboBox *formatSelector = nullptr;
    QComboBox *modeSelector = nullptr;
    QPushButton *reverseButton = nullptr;
    QPushButton *copyButton = nullptr;
    QLabel *statisticsLabel = nullptr;
    QLabel *statusLabel = nullptr;
    QLabel *detectedModeLabel = nullptr;
    QTimer *conversionTimer = nullptr;
    bool lastConversionReversible = false;
    ConversionMode reverseTargetMode = ConversionMode::AutoDetect;

    void updateStatistics();
    void scheduleConversion();
    void convertInput();
    void reverseConversion();
    void copyOutput();
    void clearAll();
};

} // namespace bayneri

#endif // BAYNERI_MAIN_WINDOW_H
