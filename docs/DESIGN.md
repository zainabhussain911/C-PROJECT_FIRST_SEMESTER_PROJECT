# Design notes

## Program flow

`main()` stores the current input string, generated transformation strings, and
detection results. It repeatedly displays a menu and dispatches the selected
action through a `switch` statement.

## Main components

| Component | Responsibility |
|---|---|
| `LolBinInfo` | Holds an operating system, legitimate purpose, security concern, and defensive recommendation. |
| `Transformer` | Provides static functions that return transformed copies of a string. |
| `Detector` | Performs a literal substring check with `std::string::find`. |
| `LolBinDatabase` | Creates and prints a small in-memory map of LOLBin descriptions. |
| `display_mitre()` | Prints the ATT&CK technique labels included in this educational example. |
| `generate_report()` | Writes the input, transformations, and available detection results to a text file. |
| `add_transform_log()` | Stores and prints a named transformation result. |
| `display_menu()` | Prints the interactive menu. |

## Transformation behavior

- **Character insertion:** adds `_` after each non-space character.
- **Environment-variable substitution:** replaces the first occurrence of `whoami`
  with `%windir%\\system32\\whoami.exe`.
- **Base64:** encodes the input bytes using the Base64 alphabet.
- **Uppercase:** converts characters using `std::toupper`.
- **Whitespace:** adds three additional spaces after each existing space.

## Detection behavior and limitations

The detector checks whether each transformed string contains the original input
as an exact, case-sensitive substring. It does not normalize case, decode Base64,
remove inserted characters, parse shell syntax, or understand command semantics.
Therefore, a `MISSED` result means only that this simple literal rule did not find
the exact input substring. It does **not** mean the string is malicious, safe,
executable, or guaranteed to evade a real security product.

The environment-variable substitution is tailored to `whoami`, while the supplied
report found in the original archive described `certutil -urlcache`. That report
does not match the current source's built-in sample list and should be treated as
an old/example output, not as a verified output from the current default workflow.

## Suggested future improvements

- Add automated tests for every transformation and detection case.
- Make the detector configurable (case sensitivity and normalization options).
- Improve input validation for the sample-selection menu.
- Record whether analysis has actually been run before generating a report.
- Separate the LOLBin data from the display code.
- Add clear timestamps and program/version information to generated reports.
