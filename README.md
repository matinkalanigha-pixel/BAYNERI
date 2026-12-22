# BAYNERI

A lightweight Universal Binary Converter built with C++17 and Qt 6 Widgets.

## Features

- Automatic input detection for supported binary text and explicitly prefixed numbers
- Text-to-binary and binary-to-text conversion
- UTF-8 text support
- Binary output formatting: 8-bit groups, one byte per line, or continuous
- Input statistics for characters, UTF-8 bytes, and bits
- Reverse conversion for supported conversions
- Dark interface with neon green accents
- Cached build: subsequent launches reuse the executable when the source has not changed

## Requirements

- C++17 compiler (`g++`)
- `pkg-config`
- Qt 6 Widgets development files

On Ubuntu or Debian-based distributions:

```bash
sudo apt install g++ pkg-config qt6-base-dev
```

## Run

```bash
chmod +x run.sh
./run.sh
```

The first run compiles the application. Later runs reuse the existing executable unless `main.cpp` changes.

To force a rebuild:

```bash
./run.sh --rebuild
```

## Contributing

BAYNERI includes basic automatic input detection, but some inputs can be ambiguous. Improving detection accuracy, handling edge cases, and adding new conversion modes are welcome contributions.

Have an idea for improving input detection or adding a useful conversion feature? Feel free to open an issue to discuss it or submit a pull request.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
