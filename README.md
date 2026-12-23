# BAYNERI

**Version 2.2.2**

A lightweight universal text and binary converter built with C++17 and Qt 6 Widgets.

## Features

- Automatic detection of readable UTF-8 binary text and unprefixed binary numbers.
- Text-to-binary and binary-to-text conversion.
- UTF-8 support, including Persian text.
- Explicit binary, octal, decimal, and hexadecimal number prefixes.
- Three binary output layouts: 8-bit groups, one byte per line, and continuous bits.
- Input statistics for Unicode characters, UTF-8 bytes, and bits.
- Reverse conversion for text/binary conversions.
- Dark interface with green accents.
- A separate conversion core that can be tested without launching the GUI.
- Preserves whitespace-only text and leading/trailing spaces during conversion.
- Clears stale results when the input changes, preventing accidental copy/reverse actions.
- Preserves Persian half-spaces (ZWNJ), combining marks, and valid Unicode format characters during UTF-8 decoding.
- Reverse switches between the matching text/binary modes, and rapid mode changes are coalesced to the final selection.
- Optional Qt Test GUI checks cover reverse conversion, mode switching, and stale-result invalidation.
- CMake build system and GitHub Actions build/test workflow.

## Why CMake?

BAYNERI uses CMake because the project is split into reusable components: the conversion core, the Qt 6 user interface, and the automated tests. Keeping the build configuration in one place makes it easier to maintain these targets as the project grows.

CMake is used only during configuration and compilation. It is not required when running the already-built BAYNERI application, and it does not add runtime CPU or memory overhead. The build configuration also makes it straightforward to integrate CTest and GitHub Actions.

## Requirements

- C++17 compiler
- CMake 3.20 or newer
- Qt 6.2 or newer (Core and Widgets)

On Ubuntu or Debian-based distributions:

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
```

## Build and run

```bash
chmod +x run.sh
./run.sh
```

The first run configures and builds the application. Later runs reuse the CMake build directory and rebuild only when required.

To clean and rebuild:

```bash
./run.sh --rebuild
```

To build and run the available automated tests without opening the application GUI (the GUI interaction tests run with Qt offscreen when Qt Test is installed):

```bash
./run.sh --test
```

## Input examples

| Input | Meaning |
| --- | --- |
| `Hello` | UTF-8 text to binary |
| `text: 01010101` | Force the input to be treated as text |
| `01000001` | UTF-8 binary text (`A`) |
| `101` | Binary number |
| `0b1010` or `bin:1010` | Explicit binary number |
| `0o17` or `oct:17` | Explicit octal number |
| `0d42` or `dec:42` | Explicit decimal number |
| `0xFF` or `hex:FF` | Explicit hexadecimal number |

Unprefixed strings containing only `0` and `1` are inherently ambiguous. BAYNERI first checks whether byte-aligned input is readable UTF-8 text. Use the `text:` prefix to force text interpretation.

## Number range

Numeric conversions currently support unsigned 64-bit integers (`0` through `18446744073709551615`). Values outside this range are rejected with an explicit error instead of being silently misinterpreted. A truly empty input is rejected, while whitespace-only input is treated as text and can be converted normally.

## Project structure

```text
BAYNERI/
├── .github/workflows/ci.yml
├── include/
│   ├── binary_converter_core.h
│   └── main_window.h
├── src/
│   ├── binary_converter_core.cpp
│   ├── main.cpp
│   └── main_window.cpp
├── tests/
│   └── test_binary_converter.cpp
├── CMakeLists.txt
├── run.sh
└── README.md
```

## License

MIT. See [LICENSE](LICENSE).


## Conversion modes (2.2)
Choose how BAYNERI interprets the input:
- **Auto Detect** — automatically identifies supported text and prefixed numbers.
- **Text → Binary** — always encodes input as UTF-8, even if it contains only `0` and `1`.
- **Binary → Text** — validates binary digits, complete 8-bit bytes, and readable UTF-8.
- **Number Conversion** — converts decimal or explicitly prefixed values between binary, decimal, octal, and hexadecimal.

In Number Conversion mode, unprefixed values are decimal. Prefixes: `0b`, `0o`, `0d`, `0x` (also `bin:`, `oct:`, `dec:`, `hex:`).

### Strict binary input examples
Valid: `01000001 01000010` → `AB`

Rejected in Binary → Text mode:
- `0100001` — incomplete byte
- `0100001X` — invalid character
- `11111111` — invalid UTF-8 byte sequence

Run regression tests with `./run.sh --test`.
