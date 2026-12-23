# BAYNERI 2.2.2 — UTF-8 & GUI Reliability Improvements

BAYNERI 2.2.2 focuses on improving conversion reliability, Unicode support, and graphical interface behavior.

This release also introduces a more organized project structure, an updated CMake build system, and expanded automated tests.

## What's New

- Improved UTF-8 and Unicode text handling.
- Better support for Persian text and special characters.
- Improved Binary ↔ Text reverse conversion.
- More reliable GUI state management when switching between conversion modes.
- Improved handling of conversion results and input changes.
- Updated project architecture with CMake.
- Expanded core and GUI test coverage.
- Added a GitHub Actions CI workflow.
- Updated project documentation and installation instructions.

## Requirements

To build BAYNERI from source, you need:

- C++17 compatible compiler (GCC or Clang).
- CMake 3.20 or newer.
- Qt 6.2 or newer.
- Qt Core and Widgets modules.

Qt Test is optional and enables additional GUI testing.

## Install Dependencies

### Ubuntu / Debian

Update package lists:

```bash
sudo apt update
```

Install the required packages:

```bash
sudo apt install build-essential cmake qt6-base-dev
```

Check your CMake version:

```bash
cmake --version
```

## Build from Source

Clone the repository:

```bash
git clone https://github.com/matinkalanigha-pixel/BAYNERI.git
cd BAYNERI
```

Make the run script executable:

```bash
chmod +x run.sh
```

Build and launch BAYNERI:

```bash
./run.sh
```

## Run Automated Tests

To rebuild the project and run the test suites:

```bash
BUILD_JOBS=1 ./run.sh --rebuild --test
```

Alternatively, run the tests using CTest:

```bash
ctest --test-dir build --output-on-failure
```

## Test Results

The local CTest run completed successfully:

- BAYNERI_core_tests: Passed
- BAYNERI_gui_tests: Passed
- Total: 2/2 test targets passed.
- Failed test targets: 0.

## Technologies

- **Programming Language:** C++17
- **GUI Framework:** Qt 6
- **Build System:** CMake
- **Testing:** CTest and Qt Test

## Contributing & Community

Contributions are welcome!

BAYNERI is an evolving open-source project, and community feedback and contributions can help improve its quality, reliability, and features.

There are several ways to help:

### Report Bugs

Found a bug or unexpected behavior?

Please open a GitHub Issue and include:

- BAYNERI version.
- Operating system.
- Steps to reproduce the problem.
- Expected behavior.
- Actual behavior.
- Error messages or screenshots, when available.

### Suggest Features

Have an idea for a new feature or improvement?

Open an Issue and describe your suggestion. Ideas and constructive feedback are always welcome.

### Contribute Code

You are welcome to contribute code improvements, bug fixes, and new features.

1. Fork the repository.
2. Create a separate branch for your changes.
3. Make your improvements.
4. Run the available tests.
5. Submit a Pull Request with a clear description of your changes.

### Improve Documentation

Documentation improvements, installation guides, examples, and translations are also appreciated.

## Source Attribution & Credits

You are welcome to study BAYNERI, contribute improvements, and create modified versions in accordance with the project's license.

When modifying, sharing, or distributing this project, please respect the original license and retain the applicable copyright and license notices.

Please also provide clear credit to the original project and its author.

**Original Project:** BAYNERI  
**Original Author:** matinkalanigha-pixel  
**Official Repository:** https://github.com/matinkalanigha-pixel/BAYNERI

When publishing modified versions, please acknowledge BAYNERI as the original source and provide a link to the original repository.

Please do not present the original project or its work as your own.

Every contribution, bug report, suggestion, and improvement is appreciated.

## Links

- **Repository:** https://github.com/matinkalanigha-pixel/BAYNERI
- **Issues:** https://github.com/matinkalanigha-pixel/BAYNERI/issues
- **Pull Requests:** https://github.com/matinkalanigha-pixel/BAYNERI/pulls

---

**Thank you for using BAYNERI and helping the project grow!**
