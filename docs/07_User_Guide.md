# 7. CalcLang User Guide

## 7.1 Introduction

This guide explains how to build and use the CalcLang interpreter from the command line and through its browser-based IDE.

## 7.2 System requirements

- Windows 10/11 or a compatible operating system.
- C++17 compiler.
- CMake.
- Python 3 for the IDE server.
- Modern browser.

## 7.3 Build the interpreter

Open PowerShell in the project root:

```powershell
cmake -S . -B build
cmake --build build
```

Confirm that the resulting executable is available as `calclang.exe` in the project root. If the build output is under a configuration directory, copy the executable to the root or update the executable path in `ui/server.py`.

## 7.4 Run a CalcLang file

Create a file named `example.cl`:

```text
x = 12;
y = 8;
print x + y;
```

Execute it:

```powershell
.\calclang.exe .\example.cl
```

Expected output:

```text
20
```

## 7.5 Inspect tokens

Use the token mode:

```powershell
.\calclang.exe --tokens .\example.cl
```

The scanner output should show token categories and their lexemes and source positions. The exact visual table format depends on the C++ token printer.

## 7.6 Use the browser IDE

1. Build the interpreter.
2. Ensure `calclang.exe` is located at the path expected by `ui/server.py`.
3. Open PowerShell in the project root.
4. Start the server:

```powershell
python ui\server.py
```

5. Open the local address:

```text
http://127.0.0.1:8000/
```

6. Enter CalcLang code or select an example program.
7. Click **Run Program** to execute the code.
8. Click **Analyze Tokens** to inspect the scanner's token output.
9. Use the Output, Token Analyzer, and Diagnostics tabs to view results.

## 7.7 IDE controls

| Control | Purpose |
|---|---|
| Examples | Loads the basic example |
| Analyze Tokens | Sends source to the scanner token mode |
| Run Program | Executes the source using the C++ interpreter |
| Clear | Clears the editor |
| Clear panel | Clears displayed results |
| A− / A+ | Changes editor font size |
| About | Shows project information |
| Example links | Loads a selected example program |

Keyboard shortcuts:

| Shortcut | Action |
|---|---|
| `Ctrl + Enter` | Run program |
| `Tab` | Insert indentation spaces |

## 7.8 Troubleshooting

### Browser displays 404 at `/`

- Confirm that `ui/index.html` exists.
- Confirm the server was started from the project root.
- Confirm the URL is `http://127.0.0.1:8000/`.

### Compiler is missing

- Confirm that `calclang.exe` exists in the project root.
- Check the `EXECUTABLE` path in `ui/server.py`.
- Rebuild the C++ project if necessary.

### Server cannot start

- Check whether port 8000 is already in use.
- Stop another process using the port or change `PORT` in `ui/server.py`.

### Program execution fails

- Try the same `.cl` program from PowerShell.
- Check the diagnostic output.
- Confirm that every statement ends with a semicolon.

### Token analysis fails

- Confirm the command-line option `--tokens` works directly.
- Check that the scanner prints token rows in the format expected by the browser interface.

## 7.9 Stopping the server

Return to the PowerShell window running the server and press:

```text
CTRL + C
```
