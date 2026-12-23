# BAYNERI 2.2.2 — Test Plan

Run automated tests first:

```bash
./run.sh --rebuild --test
```

The command builds with two jobs by default, runs the core tests, and also runs the Qt GUI interaction tests when the Qt 6 Test development component is installed. On a low-memory laptop, use:

```bash
BUILD_JOBS=1 ./run.sh --rebuild --test
```

## 1. UTF-8 and Persian text

1. Select **Text → Binary**, enter `سلام دنیا`, convert, then select **Binary → Text** and convert back. The result must exactly match `سلام دنیا`.
2. Repeat with a longer Persian paragraph containing نیم‌فاصله, punctuation, Persian digits, and at least one newline. The text must return unchanged.
3. Repeat with **8-bit groups**, **One byte per line**, and **Continuous** output formats.
4. Test text containing a combining mark and a supplementary Unicode character (for example an emoji). The round trip must preserve the exact input.
5. Test `BAYNERI-TEST-` repeated 100 times. The decoded output must exactly match the input.

## 2. Reverse button

6. Select **Text → Binary**, enter `Hello`, convert, and press **REVERSE**. The mode must switch to **Binary → Text**, and the output must be `Hello`.
7. Press **REVERSE** again. The mode must switch back to **Text → Binary**.
8. Repeat the same process with Persian text containing نیم‌فاصله.
9. In **Auto Detect**, convert ordinary text and use **REVERSE**. It must switch to **Binary → Text** and restore the original text.
10. Convert a byte-aligned binary string in **Auto Detect**, then reverse it. It must switch to **Text → Binary** and reproduce the original binary data.

## 3. Rapid mode and format changes

11. Enter `Hello`, rapidly switch through **Text → Binary**, **Binary → Text**, and back to **Text → Binary**. After the selection settles, the output must match the final selected mode.
12. Repeat with a valid decimal number such as `255`, finishing on **Number Conversion**. The output must show binary, decimal, octal, and hexadecimal values.
13. Rapidly switch the binary output format. The final output must use only the last selected format.
14. While switching modes, verify that **COPY OUTPUT** and **REVERSE** are disabled while a new result is pending, then enabled only when the final conversion succeeds.

## 4. Auto Detect and number conversion

15. Enter `12345` in **Auto Detect**. It should be treated as text.
16. Enter `0101` in **Auto Detect**. It should be treated as a non-byte-aligned binary number (decimal value 5), not UTF-8 text.
17. Enter `01000001` in **Auto Detect**. It should decode to `A`.
18. Check `0b11111111`, `0o377`, `0d255`, and `0xFF`. Each should represent the same numeric value (255).
19. Check `18446744073709551615` and confirm it is accepted. Check `18446744073709551616` and confirm overflow is reported.
20. Check invalid values such as `0b102` and `ABC` in **Number Conversion**. They must be rejected.

## 5. Validation and stability

21. In **Binary → Text**, `0100001` must be rejected as an incomplete byte.
22. In **Binary → Text**, `0100001X` must be rejected as invalid binary input.
23. In **Binary → Text**, `11111111` must be rejected as invalid UTF-8.
24. Change the input after a successful conversion. The old output must clear, and stale Copy/Reverse actions must be disabled.
25. Test **COPY OUTPUT**, **CLEAR ALL**, `Ctrl+Enter`, `Ctrl+L`, repeated conversion, and closing/reopening the application.

## Reporting a failure

For any failed test, report its number, the selected mode and binary format, the exact input, the displayed output, and the status message. Do not publish the release until the failures are resolved.
