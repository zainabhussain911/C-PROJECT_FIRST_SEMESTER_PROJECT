# LOLBinRunner

LOLBinRunner is a small **C++ command-line educational simulator** for learning how
simple keyword-based detection behaves when command strings are transformed.

It demonstrates:
- String transformations: character insertion, a limited environment-variable
  substitution example, Base64 encoding, uppercase conversion, and extra whitespace.
- A basic substring-matching detector.
- A small LOLBin reference database.
- High-level MITRE ATT&CK references.
- Exporting the current transformation and detection results to a text report.

> **Safety and scope:** This program only manipulates and analyzes strings. It does
> not execute operating-system commands, download files, or perform system changes.
> Use harmless sample strings when experimenting.

## Repository layout

```text
LOLBinRunner/
├── src/
│   └── main.cpp       # Application source code
├── docs/
│   └── DESIGN.md      # How the program is organized and its limitations
├── .gitignore
├── CMakeLists.txt
├── Makefile
└── README.md
```

## Requirements

- A C++ compiler with C++11 support (G++, Clang, or MinGW-w64).
- Optional: CMake 3.10 or newer.

## Build and run

### Windows (MinGW-w64 / MSYS2)

Open a terminal in the repository folder:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o LOLBinRunner.exe
./LOLBinRunner.exe
```

In Windows Command Prompt, run:

```bat
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o LOLBinRunner.exe
LOLBinRunner.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o LOLBinRunner
./LOLBinRunner
```

### Using CMake

```bash
cmake -S . -B build
cmake --build build
```

Then run the executable produced in the `build` directory (the exact path depends
on your operating system and generator).

## How to use

The menu provides these actions:

1. Enter a harmless command string.
2. Select one of the built-in sample strings (`whoami`, `whoami /all`, `hostname`,
   or `ipconfig`).
3. Generate the transformations for the current string.
4. Run the substring-matching detection simulation against each transformed string.
5. View the small LOLBin information database.
6. View the MITRE ATT&CK mapping text.
7. Save the current transformation and detection results to
   `LOLBinRunner_Report.txt` in the program's current working directory.
0. Exit.

Generate transformations before running analysis. Generate transformations and
analysis before expecting a report to contain detection results.

## Important interpretation notes

- The detector uses a literal, case-sensitive substring search. It is a teaching
  example, not a production security detection engine.
- The environment-variable substitution is intentionally narrow: it replaces
  the literal text `whoami` with a Windows-style path. It is not a general-purpose
  command parser.
- The transformation functions change text only. They do not prove that a
  transformed string would execute or be interpreted equivalently by an operating
  system or shell.
- Base64 is an encoding, not encryption.
- The included ATT&CK identifiers are informational labels; consult the official
  MITRE ATT&CK knowledge base for current technique descriptions.

## Upload to GitHub

1. Create a new empty repository on GitHub, for example `LOLBinRunner`.
2. Extract this project ZIP.
3. Open a terminal inside the extracted `LOLBinRunner` folder.
4. Run:

```bash
git init
git add .
git commit -m "Initial commit: LOLBinRunner educational simulator"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/LOLBinRunner.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username. If Git asks you to authenticate,
complete the sign-in flow shown by Git Credential Manager or your configured
Git client.

## License

No license is included. Add a license file only after choosing the terms under
which you want others to use, modify, and distribute the project.
