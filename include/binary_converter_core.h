#ifndef BAYNERI_BINARY_CONVERTER_CORE_H
#define BAYNERI_BINARY_CONVERTER_CORE_H

#include <QString>

namespace bayneri {

enum class BinaryFormat { GroupedBytes = 0, OneBytePerLine = 1, Continuous = 2 };
enum class ConversionMode { AutoDetect = 0, TextToBinary = 1, BinaryToText = 2, NumberConversion = 3 };
enum class InputKind { Empty, Text, ForcedText, Utf8BinaryText, BinaryNumber, DecimalNumber, OctalNumber, HexadecimalNumber, Invalid };

struct ConversionResult {
    QString output;
    QString status;
    InputKind kind = InputKind::Empty;
    bool success = false;
    bool reversible = false;
};

class BinaryConverterCore final {
public:
    [[nodiscard]] static ConversionResult convert(
        const QString &input,
        BinaryFormat format = BinaryFormat::GroupedBytes,
        ConversionMode mode = ConversionMode::AutoDetect);
};

} // namespace bayneri
#endif // BAYNERI_BINARY_CONVERTER_CORE_H
