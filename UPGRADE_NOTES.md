# BAYNERI 2.2.0 Upgrade Notes

## Conversion modes
- **Auto Detect** retains the 2.1 automatic behavior.
- **Text → Binary** always encodes input as UTF-8, including strings containing only `0` and `1`.
- **Binary → Text** accepts only `0` and `1` plus whitespace separators. The bit count must be divisible by 8 and the bytes must form readable UTF-8.
- **Number Conversion** treats unprefixed input as decimal. Prefixes: `0b`/`bin:`, `0o`/`oct:`, `0d`/`dec:`, `0x`/`hex:`.

## Build and test
```bash
./run.sh --test
./run.sh
```
The build script defaults to two parallel jobs. On memory-constrained systems use `BUILD_JOBS=1 ./run.sh --test`.

Qt 6.2 or newer and C++17 are required.

## Version 2.2.2 fixes
- UTF-8 decoding accepts valid Unicode combining marks and format characters, including Persian U+200C zero-width non-joiner (half-space).
- Reverse now selects the opposite text/binary mode before converting the output back.
- Rapid mode and format changes are coalesced with a short single-shot timer; only the final selection is rendered.
- `./run.sh --test` runs the core tests and, when Qt 6 Test is installed, offscreen GUI interaction tests.
- See `TEST-PLAN-2.2.2.md` for the manual verification checklist.
