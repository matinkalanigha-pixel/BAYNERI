#include "binary_converter_core.h"

#include <QCoreApplication>
#include <QTextStream>

#include <cstdio>

using bayneri::BinaryConverterCore;
using bayneri::BinaryFormat;
using bayneri::InputKind;

namespace {

int failures = 0;

void check(bool condition, const QString &name)
{
    QTextStream stream(stdout);
    if (condition) {
        stream << "[PASS] " << name << Qt::endl;
    } else {
        stream << "[FAIL] " << name << Qt::endl;
        ++failures;
    }
}

void runTests()
{
    const auto ascii = BinaryConverterCore::convert(
        QStringLiteral("A"), BinaryFormat::Continuous);
    check(ascii.success && ascii.output == QStringLiteral("01000001"),
          QStringLiteral("ASCII text to binary"));

    const auto utf8 = BinaryConverterCore::convert(
        QStringLiteral("سلام"), BinaryFormat::Continuous);
    const auto utf8Back = BinaryConverterCore::convert(
        utf8.output, BinaryFormat::Continuous);
    check(utf8.success && utf8Back.success
              && utf8Back.kind == InputKind::Utf8BinaryText
              && utf8Back.output == QStringLiteral("سلام"),
          QStringLiteral("UTF-8 Persian round trip"));

    const QString persianWithJoiner = QString::fromUtf8(
        "سلام، این متنِ فارسی می‌تواند چند خط داشته باشد.\n"
        "نیم‌فاصله، نشانه‌گذاری، اعداد ۱۲۳ و نویسه‌های ترکیبی حفظ شوند.");
    const auto persianEncoded = BinaryConverterCore::convert(
        persianWithJoiner, BinaryFormat::Continuous, bayneri::ConversionMode::TextToBinary);
    const auto persianDecoded = BinaryConverterCore::convert(
        persianEncoded.output, BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(persianEncoded.success && persianDecoded.success
              && persianDecoded.output == persianWithJoiner,
          QStringLiteral("Long Persian UTF-8 round trip preserves ZWNJ and newlines"));

    const auto persianAutoDecoded = BinaryConverterCore::convert(
        persianEncoded.output, BinaryFormat::Continuous);
    check(persianAutoDecoded.success
              && persianAutoDecoded.kind == InputKind::Utf8BinaryText
              && persianAutoDecoded.output == persianWithJoiner,
          QStringLiteral("Auto Detect decodes long Persian text with ZWNJ"));

    const QString persianFormatted = QString::fromUtf8(
        "متن طولانی فارسی می‌تواند شامل نیم‌فاصله و علائم باشد.");
    const auto groupedPersian = BinaryConverterCore::convert(
        persianFormatted, BinaryFormat::GroupedBytes, bayneri::ConversionMode::TextToBinary);
    const auto groupedPersianBack = BinaryConverterCore::convert(
        groupedPersian.output, BinaryFormat::GroupedBytes, bayneri::ConversionMode::BinaryToText);
    check(groupedPersian.success && groupedPersianBack.success
              && groupedPersianBack.output == persianFormatted,
          QStringLiteral("Grouped-byte Persian round trip"));

    const auto linePersian = BinaryConverterCore::convert(
        persianFormatted, BinaryFormat::OneBytePerLine, bayneri::ConversionMode::TextToBinary);
    const auto linePersianBack = BinaryConverterCore::convert(
        linePersian.output, BinaryFormat::OneBytePerLine, bayneri::ConversionMode::BinaryToText);
    check(linePersian.success && linePersianBack.success
              && linePersianBack.output == persianFormatted,
          QStringLiteral("One-byte-per-line Persian round trip"));

    const QString unicodeExtended = QString::fromUtf8("Café — فارسی 👩‍💻");
    const auto unicodeExtendedEncoded = BinaryConverterCore::convert(
        unicodeExtended, BinaryFormat::Continuous, bayneri::ConversionMode::TextToBinary);
    const auto unicodeExtendedDecoded = BinaryConverterCore::convert(
        unicodeExtendedEncoded.output, BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(unicodeExtendedEncoded.success && unicodeExtendedDecoded.success
              && unicodeExtendedDecoded.output == unicodeExtended,
          QStringLiteral("Combining marks and supplementary Unicode round trip"));

    const QString longAscii = QStringLiteral("BAYNERI-TEST-").repeated(1000);
    const auto longEncoded = BinaryConverterCore::convert(
        longAscii, BinaryFormat::Continuous, bayneri::ConversionMode::TextToBinary);
    const auto longDecoded = BinaryConverterCore::convert(
        longEncoded.output, BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(longEncoded.success && longDecoded.success && longDecoded.output == longAscii,
          QStringLiteral("Large text round trip (13,000 ASCII characters)"));

    const auto forcedBinaryLookingText = BinaryConverterCore::convert(
        QStringLiteral("text: 01010101"), BinaryFormat::Continuous);
    const auto forcedBinaryLookingTextBack = BinaryConverterCore::convert(
        forcedBinaryLookingText.output, BinaryFormat::Continuous);
    check(forcedBinaryLookingText.success
              && forcedBinaryLookingText.kind == InputKind::ForcedText
              && forcedBinaryLookingTextBack.output == QStringLiteral(" 01010101"),
          QStringLiteral("Forced text avoids binary auto-detection"));

    const auto preservedWhitespace = BinaryConverterCore::convert(
        QStringLiteral("text:  keep spaces  "), BinaryFormat::Continuous);
    const auto preservedWhitespaceBack = BinaryConverterCore::convert(
        preservedWhitespace.output, BinaryFormat::Continuous);
    check(preservedWhitespaceBack.success
              && preservedWhitespaceBack.output == QStringLiteral("  keep spaces  "),
          QStringLiteral("Forced text preserves leading and trailing spaces"));

    const auto hex = BinaryConverterCore::convert(
        QStringLiteral("0xFF"), BinaryFormat::Continuous);
    check(hex.success && hex.kind == InputKind::HexadecimalNumber
              && hex.output.contains(QStringLiteral("Decimal: 0d255"))
              && hex.output.contains(QStringLiteral("Hexadecimal: 0xFF")),
          QStringLiteral("Prefixed hexadecimal number"));

    const auto decimal = BinaryConverterCore::convert(
        QStringLiteral("dec: 42"), BinaryFormat::Continuous);
    check(decimal.success && decimal.output.contains(QStringLiteral("Binary: 0b101010")),
          QStringLiteral("Prefixed decimal number"));

    const auto invalidPrefix = BinaryConverterCore::convert(
        QStringLiteral("0b102"), BinaryFormat::Continuous);
    check(!invalidPrefix.success
              && invalidPrefix.status.contains(QStringLiteral("Invalid digits")),
          QStringLiteral("Invalid prefixed number is rejected"));

    const auto overflow = BinaryConverterCore::convert(
        QStringLiteral("0x10000000000000000"), BinaryFormat::Continuous);
    check(!overflow.success
              && overflow.status.contains(QStringLiteral("64-bit")),
          QStringLiteral("Unsigned 64-bit overflow is reported"));

    const auto maximumUnsigned = BinaryConverterCore::convert(
        QStringLiteral("0xFFFFFFFFFFFFFFFF"), BinaryFormat::Continuous);
    check(maximumUnsigned.success
              && maximumUnsigned.output.contains(
                  QStringLiteral("Decimal: 0d18446744073709551615")),
          QStringLiteral("Maximum unsigned 64-bit value is accepted"));

    const auto byteAlignedBinary = BinaryConverterCore::convert(
        QStringLiteral("01000001"), BinaryFormat::Continuous);
    check(byteAlignedBinary.success
              && byteAlignedBinary.kind == InputKind::Utf8BinaryText
              && byteAlignedBinary.output == QStringLiteral("A"),
          QStringLiteral("Byte-aligned binary is decoded as UTF-8 text"));

    const auto shortBinaryNumber = BinaryConverterCore::convert(
        QStringLiteral("101"), BinaryFormat::Continuous);
    check(shortBinaryNumber.success
              && shortBinaryNumber.kind == InputKind::BinaryNumber
              && shortBinaryNumber.output.contains(QStringLiteral("Decimal: 0d5")),
          QStringLiteral("Non-byte-aligned binary is treated as a number"));

    const auto empty = BinaryConverterCore::convert(
        QString{}, BinaryFormat::Continuous);
    check(!empty.success && empty.kind == InputKind::Empty,
          QStringLiteral("Truly empty input is classified separately"));

    const auto whitespaceOnly = BinaryConverterCore::convert(
        QStringLiteral(" "), BinaryFormat::Continuous);
    check(whitespaceOnly.success
              && whitespaceOnly.kind == InputKind::Text
              && whitespaceOnly.output == QStringLiteral("00100000"),
          QStringLiteral("A single space is converted as text"));

    const auto whitespaceRoundTrip = BinaryConverterCore::convert(
        whitespaceOnly.output, BinaryFormat::Continuous);
    check(whitespaceRoundTrip.success
              && whitespaceRoundTrip.kind == InputKind::Utf8BinaryText
              && whitespaceRoundTrip.output == QStringLiteral(" "),
          QStringLiteral("Whitespace-only text round trip"));

    const auto newline = BinaryConverterCore::convert(
        QStringLiteral("\n"), BinaryFormat::Continuous);
    check(newline.success && newline.output == QStringLiteral("00001010"),
          QStringLiteral("Newline is preserved as text data"));

    const auto spacedText = BinaryConverterCore::convert(
        QStringLiteral(" A "), BinaryFormat::Continuous);
    const auto spacedTextBack = BinaryConverterCore::convert(
        spacedText.output, BinaryFormat::Continuous);
    check(spacedText.success && spacedTextBack.success
              && spacedTextBack.output == QStringLiteral(" A "),
          QStringLiteral("Leading and trailing text spaces are preserved"));

    const auto groupedBinary = BinaryConverterCore::convert(
        QStringLiteral("01000001 01000010"), BinaryFormat::Continuous);
    check(groupedBinary.success
              && groupedBinary.kind == InputKind::Utf8BinaryText
              && groupedBinary.output == QStringLiteral("AB"),
          QStringLiteral("Whitespace-separated binary bytes are decoded"));

    const auto octal = BinaryConverterCore::convert(
        QStringLiteral("0o17"), BinaryFormat::Continuous);
    check(octal.success
              && octal.kind == InputKind::OctalNumber
              && octal.output.contains(QStringLiteral("Decimal: 0d15")),
          QStringLiteral("Prefixed octal number"));

    const auto unprefixedOverflow = BinaryConverterCore::convert(
        QString(65, QChar(u'1')), BinaryFormat::Continuous);
    check(!unprefixedOverflow.success
              && unprefixedOverflow.status.contains(QStringLiteral("64-bit")),
          QStringLiteral("Unprefixed binary overflow is reported"));

    const auto grouped = BinaryConverterCore::convert(
        QStringLiteral("AB"), BinaryFormat::GroupedBytes);
    check(grouped.success
              && grouped.output == QStringLiteral("01000001 01000010"),
          QStringLiteral("Grouped-byte output format"));

    const auto lines = BinaryConverterCore::convert(
        QStringLiteral("AB"), BinaryFormat::OneBytePerLine);
    check(lines.success
              && lines.output == QStringLiteral("01000001\n01000010"),
          QStringLiteral("One-byte-per-line output format"));

    const auto explicitText = BinaryConverterCore::convert(
        QStringLiteral("0101"), BinaryFormat::Continuous, bayneri::ConversionMode::TextToBinary);
    const auto explicitTextBack = BinaryConverterCore::convert(
        explicitText.output, BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(explicitText.success
              && explicitText.output == QStringLiteral("00110000001100010011000000110001")
              && explicitTextBack.success
              && explicitTextBack.output == QStringLiteral("0101"),
          QStringLiteral("Explicit text mode preserves binary-looking text (4 UTF-8 bytes)"));

    const auto strictBinary = BinaryConverterCore::convert(
        QStringLiteral("01000001 01000010"), BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(strictBinary.success && strictBinary.output == QStringLiteral("AB"),
          QStringLiteral("Explicit binary-to-text mode decodes bytes"));

    const auto invalidCharacter = BinaryConverterCore::convert(
        QStringLiteral("01000010 0100001X 01001110"), BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(!invalidCharacter.success && invalidCharacter.status.contains(QStringLiteral("only 0 and 1")),
          QStringLiteral("Strict binary mode rejects invalid characters"));

    const auto incompleteByte = BinaryConverterCore::convert(
        QStringLiteral("01000010 0100001"), BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(!incompleteByte.success && incompleteByte.status.contains(QStringLiteral("multiple of 8")),
          QStringLiteral("Strict binary mode rejects incomplete bytes"));

    const auto invalidUtf8 = BinaryConverterCore::convert(
        QStringLiteral("11111111"), BinaryFormat::Continuous, bayneri::ConversionMode::BinaryToText);
    check(!invalidUtf8.success && invalidUtf8.status.contains(QStringLiteral("UTF-8")),
          QStringLiteral("Strict binary mode rejects invalid UTF-8"));

    const auto decimalMode = BinaryConverterCore::convert(
        QStringLiteral("255"), BinaryFormat::Continuous, bayneri::ConversionMode::NumberConversion);
    check(decimalMode.success && decimalMode.output.contains(QStringLiteral("Hexadecimal: 0xFF")),
          QStringLiteral("Explicit number mode converts decimal values"));

    const auto prefixedBinaryMode = BinaryConverterCore::convert(
        QStringLiteral("0b11111111"), BinaryFormat::Continuous, bayneri::ConversionMode::NumberConversion);
    check(prefixedBinaryMode.success && prefixedBinaryMode.output.contains(QStringLiteral("Decimal: 0d255")),
          QStringLiteral("Explicit number mode accepts prefixed binary"));
}

} // namespace

int main(int argc, char *argv[])
{
    QCoreApplication application(argc, argv);
    runTests();

    QTextStream stream(stdout);
    stream << Qt::endl << "Test summary: " << (failures == 0 ? "all passed" : "failures found")
           << " (" << failures << " failed)" << Qt::endl;
    return failures == 0 ? 0 : 1;
}
