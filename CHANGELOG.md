# Changelog

## [2.2.2] - 2026-12-23

### Fixed
- UTF-8 validation now accepts valid Unicode combining marks and format characters, including Persian zero-width non-joiners (half-spaces).
- Reverse now switches to the opposite text/binary conversion mode instead of repeating the current mode.
- Rapid mode/format changes are debounced so the final selection determines the displayed result.
- Mode changes invalidate stale Copy/Reverse actions while the new conversion is pending.

### Added
- Regression tests for long Persian text, ZWNJ, newlines, combining marks, supplementary Unicode, and large inputs.
- Optional Qt GUI tests for reverse conversion, rapid mode changes, and stale-result invalidation.

## [2.2.1] - 2026-12-23

### Fixed
- Corrected the explicit text-mode regression test: four ASCII characters (`0101`) must produce 32 bits, not 16. Added a round-trip assertion. No conversion behavior changed.

## [2.2.0] - 2026-12-23

### Added
- Selectable Auto Detect, Text to Binary, Binary to Text, and Number Conversion modes.
- Strict binary validation in Binary to Text mode.
- Clear errors for invalid digits, incomplete bytes, and invalid UTF-8.
- Regression tests for malformed binary and explicit conversion modes.

### Changed
- Added conversion-mode selection to the Qt interface.
- Renamed the primary action to `CONVERT`.

## [2.1.0]
- Separated the conversion core from the Qt Widgets interface.
- Added UTF-8 text conversion, prefixed integer conversion, and core tests.
