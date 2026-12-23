# BAYNERI 2.2.2 — UTF-8 & GUI Reliability Improvements

BAYNERI 2.2.2 focuses on improving conversion reliability, Unicode support, and graphical interface behavior.

This release introduces an improved project architecture, a CMake-based build system, expanded automated tests, and better support for cross-platform development.

## What's New

- Improved UTF-8 and Unicode text handling.
- Better support for Persian text, half-spaces, and special characters.
- Improved Binary ↔ Text reverse conversion.
- More reliable GUI state management when switching between conversion modes.
- Improved handling of conversion results and input changes.
- Updated project architecture with CMake.
- Expanded core and GUI automated tests.
- Improved project documentation.
- Added automated build and test checks using GitHub Actions.

## GitHub Actions — Continuous Integration (CI)

BAYNERI uses GitHub Actions to automatically build and test the project.

Whenever new code is pushed to the repository or a Pull Request is opened, GitHub automatically runs the configured workflow.

The CI workflow performs the following steps:

1. Checks out the repository source code.
2. Installs the required build dependencies on Ubuntu.
3. Configures the project using CMake.
4. Builds the application.
5. Runs the automated test suites.

This process helps contributors detect build errors and test failures before changes are merged into the main branch.

**Note:** The current CI workflow runs on Ubuntu. GitHub Actions is a development and testing tool and does not need to be installed by BAYNERI users.

## Requirements

To build BAYNERI from source, you need:

- C++17 compatible compiler.
- CMake 3.20 or newer.
- Qt 6.2 or newer.
- Qt Core and Widgets modules.

Qt Test is optional and enables additional GUI interaction tests.

---

# Installation & Build Instructions

BAYNERI uses CMake and Qt 6, making its source code suitable for building on Linux, Windows, and macOS.

This release provides source code. Prebuilt Windows and macOS installers are not included.

## 1. Linux

### Ubuntu / Debian

Install the required dependencies:

```bash
sudo apt update
sudo apt install -y build-essential cmake qt6-base-dev
```

Check your CMake version:

```bash
cmake --version
```

Make sure it is version 3.20 or newer.

Clone the repository:

```bash
git clone https://github.com/matinkalanigha-pixel/BAYNERI.git
cd BAYNERI
```

Build and launch:

```bash
chmod +x run.sh
./run.sh
```

To rebuild the project:

```bash
./run.sh --rebuild
```

To run the automated tests:

```bash
BUILD_JOBS=1 ./run.sh --test
```

## 2. Windows

### Required Software

Install the following:

- Visual Studio 2022 or Visual Studio 2022 Build Tools.
- Desktop development with C++ workload.
- CMake 3.20 or newer.
- Qt 6.2 or newer.

During Qt installation, select the Qt 6 desktop components that match your compiler.

For the instructions below, use the MSVC 2022 64-bit Qt kit.

Make sure the Qt Core and Widgets modules are installed. Qt Test is optional.

### Build Instructions

Open Developer PowerShell for Visual Studio 2022.

Clone the repository:

```powershell
git clone https://github.com/matinkalanigha-pixel/BAYNERI.git
cd BAYNERI
```

Configure the project:

```powershell
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64" -DBUILD_TESTING=ON
```

Replace `6.x.x` with your installed Qt version.

Build BAYNERI:

```powershell
cmake --build build --config Release --parallel 2
```

Run the tests:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

Add your Qt installation's bin directory to PATH:

```powershell
$env:Path = "C:\Qt\6.x.x\msvc2022_64\bin;$env:Path"
```

Launch the application:

```powershell
.\build\Release\BAYNERI.exe
```

## 3. macOS

### Required Software

- Xcode Command Line Tools.
- Homebrew.
- CMake 3.20 or newer.
- Qt 6.2 or newer.

Install Xcode Command Line Tools:

```bash
xcode-select --install
```

Install CMake and Qt:

```bash
brew install cmake qt
```

Clone the repository:

```bash
git clone https://github.com/matinkalanigha-pixel/BAYNERI.git
cd BAYNERI
```

Configure the project:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
```

Build:

```bash
cmake --build build --parallel 2
```

Run automated tests:

```bash
ctest --test-dir build --output-on-failure
```

Launch BAYNERI:

```bash
./build/BAYNERI
```

---

## Automated Test Results

The local CTest run on Ubuntu completed successfully:

| Test Target | Result |
|---|---|
| BAYNERI_core_tests | Passed |
| BAYNERI_gui_tests | Passed |
| Total | 2/2 Passed |

No CTest failures were reported in this run.

## Technologies

- Programming Language: C++17
- GUI Framework: Qt 6 Widgets
- Build System: CMake
- Testing Framework: Qt Test
- Test Runner: CTest
- Continuous Integration: GitHub Actions

---

# Contributing & Community

Contributions are welcome!

BAYNERI is an evolving open-source project. Community feedback, bug reports, and code contributions can help make it better.

There are several ways to contribute:

### Report Bugs

Found a bug or unexpected behavior?

Please open a GitHub Issue and include:

- BAYNERI version.
- Operating system.
- Steps to reproduce the problem.
- Expected behavior.
- Actual behavior.
- Error messages or screenshots, if available.

### Suggest New Features

Have an idea for a useful feature or improvement?

Open an Issue and describe your suggestion. Constructive feedback and new ideas are always appreciated.

### Contribute Code

You are welcome to improve the code, fix bugs, or add new features.

1. Fork the repository.
2. Create a separate branch.
3. Make your changes.
4. Build the project and run the available tests.
5. Submit a Pull Request describing your improvements.

### Improve Documentation

Documentation improvements, installation guides, examples, and translations are also welcome.

## License — MIT

BAYNERI is distributed under the MIT License.

Copyright (c) 2026 matinkalanigha-pixel

The MIT License permits users to:

- Use the software.
- Copy and modify the source code.
- Merge and distribute modified versions.
- Publish and sublicense the software.
- Use and distribute the software commercially.

The original copyright notice and the MIT License permission notice must be retained in copies or substantial portions of the software.

See the repository's `LICENSE` file for the complete license text.

## Source Attribution & Credits

You are welcome to study BAYNERI, modify it, and build upon it under the terms of the MIT License.

When sharing or distributing modified versions, please retain the original copyright and license notices.

We also kindly request that you acknowledge the original project and provide a link to its repository.

**Original Project:** BAYNERI  
**Original Author:** matinkalanigha-pixel

When publishing a modified version, please mention BAYNERI as the original source and link back to the original repository.

Please do not present the original project or its work as your own.

## Project Links

- Repository: BAYNERI
- Bug Reports: GitHub Issues
- Contributions: Pull Requests

---

Thank you for using BAYNERI, reporting bugs, sharing ideas, and contributing to the project.

Every contribution helps BAYNERI grow!
