#include "binary_converter_core.h"

#include <QStringDecoder>
#include <QStringList>
#include <QByteArray>
#include <QChar>

#include <charconv>
#include <cstdint>
#include <system_error>

namespace bayneri {
namespace {

enum class NumberParseState {
    Success,
    Invalid,
    Overflow
};

struct PrefixInfo {
    qsizetype length = 0;
    int base = 10;
    InputKind kind = InputKind::Invalid;
    QString name;
    bool found = false;
};

QString removeWhitespace(const QString &source)
{
    QString compact;
    compact.reserve(source.size());

    for (const QChar character : source) {
        if (!character.isSpace())
            compact.append(character);
    }

    return compact;
}

QString formatBits(const QString &bits, BinaryFormat format)
{
    if (format == BinaryFormat::Continuous)
        return bits;

    QStringList groups;
    groups.reserve((bits.size() + 7) / 8);

    for (qsizetype index = 0; index < bits.size(); index += 8)
        groups.append(bits.mid(index, 8));

    const QChar separator = format == BinaryFormat::OneBytePerLine
        ? QLatin1Char('\n')
        : QLatin1Char(' ');

    return groups.join(separator);
}

NumberParseState parseUnsignedNumber(
    const QString &digits,
    int base,
    quint64 &value)
{
    if (digits.isEmpty())
        return NumberParseState::Invalid;

    const QByteArray latinDigits = digits.toLatin1();
    if (latinDigits.size() != digits.size())
        return NumberParseState::Invalid;

    quint64 parsed = 0;
    const char *begin = latinDigits.constData();
    const char *end = begin + latinDigits.size();
    const auto result = std::from_chars(begin, end, parsed, base);

    if (result.ec == std::errc::result_out_of_range)
        return NumberParseState::Overflow;

    if (result.ec != std::errc{} || result.ptr != end)
        return NumberParseState::Invalid;

    value = parsed;
    return NumberParseState::Success;
}

PrefixInfo detectPrefix(const QString &source)
{
    const QString lower = source.toLower();

    const auto match = [&lower](const QString &prefix,
                                int base,
                                InputKind kind,
                                const QString &name) -> PrefixInfo {
        if (!lower.startsWith(prefix))
            return {};

        return {prefix.size(), base, kind, name, true};
    };

    const PrefixInfo prefixes[] = {
        match(QStringLiteral("0b"), 2, InputKind::BinaryNumber, QStringLiteral("Binary number")),
        match(QStringLiteral("bin:"), 2, InputKind::BinaryNumber, QStringLiteral("Binary number")),
        match(QStringLiteral("0x"), 16, InputKind::HexadecimalNumber, QStringLiteral("Hexadecimal number")),
        match(QStringLiteral("hex:"), 16, InputKind::HexadecimalNumber, QStringLiteral("Hexadecimal number")),
        match(QStringLiteral("0o"), 8, InputKind::OctalNumber, QStringLiteral("Octal number")),
        match(QStringLiteral("oct:"), 8, InputKind::OctalNumber, QStringLiteral("Octal number")),
        match(QStringLiteral("0d"), 10, InputKind::DecimalNumber, QStringLiteral("Decimal number")),
        match(QStringLiteral("dec:"), 10, InputKind::DecimalNumber, QStringLiteral("Decimal number"))
    };

    for (const PrefixInfo &prefix : prefixes) {
        if (prefix.found)
            return prefix;
    }

    return {};
}

bool isReadableText(const QString &text)
{
    if (text.isEmpty())
        return false;

    for (qsizetype index = 0; index < text.size(); ++index) {
        const QChar character = text.at(index);

        if (character.isHighSurrogate()) {
            if (index + 1 >= text.size() || !text.at(index + 1).isLowSurrogate())
                return false;
            ++index;
            continue;
        }

        if (character.isLowSurrogate())
            return false;

        // Persian and other scripts legitimately use combining marks and
        // Unicode format characters. In particular, U+200C ZERO WIDTH
        // NON-JOINER is essential for Persian half-spaces. These characters
        // are valid UTF-8 text even though some of them are not classified as
        // printable by Qt. Continue rejecting control characters and other
        // non-text code points.
        const QChar::Category category = character.category();
        const bool unicodeTextMark =
            category == QChar::Mark_NonSpacing ||
            category == QChar::Mark_SpacingCombining ||
            category == QChar::Mark_Enclosing;
        const bool unicodeFormatCharacter = category == QChar::Other_Format;

        if (!character.isPrint() && !character.isSpace()
            && !unicodeTextMark && !unicodeFormatCharacter) {
            return false;
        }
    }

    return true;
}

bool decodeUtf8(const QByteArray &bytes, QString &text)
{
    QStringDecoder decoder(QStringDecoder::Utf8);
    text = decoder(bytes);
    return !decoder.hasError() && isReadableText(text);
}

QString encodeText(const QString &text, BinaryFormat format)
{
    const QByteArray bytes = text.toUtf8();
    QString bits;
    bits.reserve(bytes.size() * 8);

    for (const char rawByte : bytes) {
        const auto byte = static_cast<unsigned char>(rawByte);
        for (int bit = 7; bit >= 0; --bit) {
            bits.append((byte & (1U << bit)) != 0
                ? QLatin1Char('1')
                : QLatin1Char('0'));
        }
    }

    return formatBits(bits, format);
}

QByteArray binaryToBytes(const QString &bits)
{
    QByteArray bytes;
    bytes.reserve(bits.size() / 8);

    for (qsizetype index = 0; index < bits.size(); index += 8) {
        unsigned char value = 0;
        for (qsizetype bitIndex = 0; bitIndex < 8; ++bitIndex) {
            value = static_cast<unsigned char>(value << 1U);
            if (bits.at(index + bitIndex) == QLatin1Char('1'))
                value = static_cast<unsigned char>(value | 1U);
        }
        bytes.append(static_cast<char>(value));
    }

    return bytes;
}

QString numberSummary(quint64 value, BinaryFormat format)
{
    const QString binary = formatBits(QString::number(value, 2), format);
    const QString decimal = QString::number(value, 10);
    const QString octal = QString::number(value, 8);
    const QString hexadecimal = QString::number(value, 16).toUpper();

    return QStringLiteral(
        "Binary: 0b%1\nDecimal: 0d%2\nOctal: 0o%3\nHexadecimal: 0x%4")
        .arg(binary, decimal, octal, hexadecimal);
}

ConversionResult failure(const QString &message)
{
    return {{}, message, InputKind::Invalid, false, false};
}

ConversionResult convertPrefixedNumber(
    const QString &source,
    BinaryFormat format,
    const PrefixInfo &prefix)
{
    const QString digits = removeWhitespace(source.mid(prefix.length));
    quint64 value = 0;
    const NumberParseState state = parseUnsignedNumber(digits, prefix.base, value);

    if (state == NumberParseState::Overflow) {
        return failure(QStringLiteral(
            "Number is outside the supported unsigned 64-bit range."));
    }

    if (state != NumberParseState::Success) {
        return failure(QStringLiteral(
            "Invalid digits for the selected number base."));
    }

    return {
        numberSummary(value, format),
        QStringLiteral("Detected: %1").arg(prefix.name),
        prefix.kind,
        true,
        false
    };
}

} // namespace

ConversionResult convertAuto(
    const QString &input,
    BinaryFormat format)
{
    if (input.isEmpty()) {
        return {
            {},
            QStringLiteral("Input is empty."),
            InputKind::Empty,
            false,
            false
        };
    }

    // Ignore leading whitespace only while looking for an explicit mode.
    // The original text is retained for normal text conversion.
    qsizetype firstNonSpace = 0;
    while (firstNonSpace < input.size() && input.at(firstNonSpace).isSpace())
        ++firstNonSpace;

    const QString source = input.mid(firstNonSpace);
    const QString trimmedSource = source.trimmed();

    // Whitespace-only input is valid text. Only a truly empty QString is empty.
    if (source.startsWith(QStringLiteral("text:"), Qt::CaseInsensitive)) {
        const QString forcedText = source.mid(5);
        if (forcedText.isEmpty())
            return failure(QStringLiteral("Text input is empty."));

        return {
            encodeText(forcedText, format),
            QStringLiteral("Detected: Text (forced)"),
            InputKind::ForcedText,
            true,
            true
        };
    }

    const PrefixInfo prefix = detectPrefix(trimmedSource);
    if (prefix.found)
        return convertPrefixedNumber(trimmedSource, format, prefix);

    QString compact = removeWhitespace(trimmedSource);
    bool onlyBinaryDigits = !compact.isEmpty();

    for (const QChar character : compact) {
        if (character != QLatin1Char('0') && character != QLatin1Char('1')) {
            onlyBinaryDigits = false;
            break;
        }
    }

    if (onlyBinaryDigits) {
        if (compact.size() % 8 == 0) {
            const QByteArray bytes = binaryToBytes(compact);
            QString decoded;

            if (decodeUtf8(bytes, decoded)) {
                return {
                    decoded,
                    QStringLiteral("Detected: UTF-8 binary text"),
                    InputKind::Utf8BinaryText,
                    true,
                    true
                };
            }
        }

        quint64 value = 0;
        const NumberParseState state = parseUnsignedNumber(compact, 2, value);

        if (state == NumberParseState::Success) {
            return {
                numberSummary(value, format),
                QStringLiteral("Detected: Binary number"),
                InputKind::BinaryNumber,
                true,
                false
            };
        }

        if (state == NumberParseState::Overflow) {
            return failure(QStringLiteral(
                "Binary input is not readable UTF-8 text and exceeds the 64-bit numeric limit."));
        }
    }

    return {
        encodeText(input, format),
        QStringLiteral("Detected: Text"),
        InputKind::Text,
        true,
        true
    };
}


ConversionResult BinaryConverterCore::convert(
    const QString &input, BinaryFormat format, ConversionMode mode)
{
    if (mode == ConversionMode::AutoDetect)
        return convertAuto(input, format);
    if (input.isEmpty())
        return {{}, QStringLiteral("Input is empty."), InputKind::Empty, false, false};

    if (mode == ConversionMode::TextToBinary) {
        return {encodeText(input, format), QStringLiteral("Converted: Text to UTF-8 binary"),
                InputKind::ForcedText, true, true};
    }

    if (mode == ConversionMode::BinaryToText) {
        const QString compact = removeWhitespace(input);
        if (compact.isEmpty())
            return failure(QStringLiteral("Binary input is empty."));
        for (const QChar character : compact) {
            if (character != QLatin1Char('0') && character != QLatin1Char('1'))
                return failure(QStringLiteral("Invalid binary input: use only 0 and 1, with optional whitespace separators."));
        }
        if (compact.size() % 8 != 0)
            return failure(QStringLiteral("Incomplete binary byte: the bit count must be a multiple of 8."));
        QString decoded;
        if (!decodeUtf8(binaryToBytes(compact), decoded))
            return failure(QStringLiteral("The binary bytes are not valid readable UTF-8 text."));
        return {decoded, QStringLiteral("Converted: UTF-8 binary to text"),
                InputKind::Utf8BinaryText, true, true};
    }

    const QString source = input.trimmed();
    const PrefixInfo prefix = detectPrefix(source);
    if (prefix.found)
        return convertPrefixedNumber(source, format, prefix);
    quint64 value = 0;
    const NumberParseState state = parseUnsignedNumber(removeWhitespace(source), 10, value);
    if (state == NumberParseState::Overflow)
        return failure(QStringLiteral("Number is outside the supported unsigned 64-bit range."));
    if (state != NumberParseState::Success)
        return failure(QStringLiteral("Invalid number. Use decimal digits or a prefix: 0b, 0o, 0d, or 0x."));
    return {numberSummary(value, format), QStringLiteral("Converted: Decimal number"),
            InputKind::DecimalNumber, true, false};
}

} // namespace bayneri
