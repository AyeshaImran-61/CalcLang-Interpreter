# CalcLang — Calculator Language Interpreter

<p align="center">
  <strong>A Custom Programming Language Built with C++17</strong><br>
  A scanner, recursive-descent parser, and expression evaluator with an interactive web-based IDE.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-blue" alt="C++17">
  <img src="https://img.shields.io/badge/Compiler-Interpreter-orange" alt="Interpreter">
  <img src="https://img.shields.io/badge/Parsing-Recursive%20Descent-purple" alt="Recursive Descent">
  <img src="https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JavaScript-green" alt="Frontend">
  <img src="https://img.shields.io/badge/Status-Academic%20Project-success" alt="Academic Project">
</p>

---

## Overview

**CalcLang** is a custom calculator programming language developed as a Compiler Construction project. It demonstrates the fundamental concepts of language processing through a hand-written lexical scanner, recursive-descent parser, symbol table, and expression evaluator.

The project accepts source files written in `.cl` format, identifies tokens, validates syntax, evaluates expressions, manages variables, and reports meaningful errors with line and column information.

It also includes a browser-based interface that allows users to write CalcLang programs, execute them, inspect tokens, and view program output.

### Web IDE

![CalcLang Web IDE](docs/evidence/dashboard.png)

*The CalcLang browser-based development environment.*

### Program Execution

![Successful Execution](docs/evidence/output.png)

*Executing a CalcLang program and displaying its output.*

### Token Analysis

![Token Analysis](docs/evidence/token_analyzer.png)

*Lexical analysis showing recognized tokens.*


## Key Features

- **Lexical Analysis:** Recognizes numbers, identifiers, keywords, operators, and punctuation.
- **Syntax Analysis:** Uses a hand-written recursive-descent parser.
- **Expression Evaluation:** Evaluates arithmetic expressions according to precedence and associativity.
- **Variable Management:** Supports variable declaration through assignment, updates, and lookup.
- **Symbol Table:** Stores variable names and their associated values.
- **Print Statements:** Displays evaluated expressions.
- **Error Handling:** Reports lexical, syntax, and runtime errors with source locations.
- **Comments:** Supports single-line comments beginning with `#`.
- **Token Analyzer:** Displays the tokens recognized by the scanner.
- **Web IDE:** Provides a browser-based interface for writing and executing programs.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Scanner, parser, and interpreter |
| CMake | Build configuration |
| Python | Local web server |
| HTML | Web interface structure |
| CSS | Interface styling |
| JavaScript | Browser interactions |

## Language Features

CalcLang supports:

| Feature | Example |
|---|---|
| Addition | `print 5 + 3;` |
| Subtraction | `print 10 - 4;` |
| Multiplication | `print 6 * 2;` |
| Division | `print 20 / 5;` |
| Exponentiation | `print 2 ^ 3;` |
| Parentheses | `print (2 + 3) * 4;` |
| Variables | `total = 100;` |
| Variable updates | `total = total + 50;` |
| Print statements | `print total;` |
| Decimal numbers | `print 12.5 + 2.5;` |
| Unary operators | `print -5;` |
| Comments | `# This is a comment` |

### Operator Precedence

| Priority | Operators | Associativity |
|---|---|---|
| 1 | Parentheses `()` | Grouping |
| 2 | Exponentiation `^` | Right-to-left |
| 3 | Unary `+`, `-` | Right-to-left |
| 4 | Multiplication `*`, division `/` | Left-to-right |
| 5 | Addition `+`, subtraction `-` | Left-to-right |

## Example Program

```text
# CalcLang example program

a = 10;
b = 20;

total = a + b * 2;

print total;
print (a + b) * 2;

# Exponentiation
print 2 ^ 3 ^ 2;

# Unary operators
print -2 ^ 2;
print 2 ^ -2;
```

### Expected Output

```text
50
60
512
-4
0.25
```

## Compiler Architecture

CalcLang follows a simplified compiler/interpreter workflow:

```mermaid
flowchart TD
    A["CalcLang Source Code (.cl)"] --> B["Lexical Scanner"]
    B --> C["Token Stream"]
    C --> D["Recursive-Descent Parser"]
    D --> E["Syntax Validation"]
    E --> F["Expression Evaluation"]
    F --> G["Symbol Table"]
    G --> H["Program Output"]

    B --> I["Lexical Errors"]
    D --> J["Syntax Errors"]
    F --> K["Runtime Errors"]
```

### Main Components

| Component | Responsibility |
|---|---|
| Scanner | Converts source code into tokens |
| Parser | Validates grammar using recursive descent |
| Symbol Table | Stores and retrieves variables |
| Evaluator | Calculates arithmetic expressions |
| Main Program | Handles execution and error reporting |
| Web Server | Connects the browser interface to the interpreter |

## Project Structure

```text
CalcLang-Interpreter/
│
├── src/
│   ├── main.cpp
│   ├── token.h
│   ├── scanner.h
│   ├── scanner.cpp
│   ├── parser.h
│   ├── parser.cpp
│   ├── symbol_table.h
│   └── symbol_table.cpp
│
├── tests/
│   └── comprehensive_test.cl
│
├── docs/
│   ├── evidence/
│   ├── 01_Project_Overview.md
│   ├── 02_Language_Specification.md
│   ├── 03_Compiler_Design.md
│   ├── 04_Grammar_Analysis.md
│   ├── 05_Parser_and_Evaluation.md
│   ├── 06_Testing_Report.md
│   ├── 07_User_Guide.md
│   └── 08_Team_Collaboration.md
│
├── ui/
│   ├── server.py
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Installation and Setup

### Requirements

- Windows, Linux, or macOS
- C++17-compatible compiler
- CMake
- Python 3

### 1. Clone the Repository

```bash
git clone <https://github.com/AyeshaImran-61/CalcLang-InterpreterL>
cd CalcLang-Interpreter
```

### 2. Build the Interpreter

```bash
cmake -S . -B build
cmake --build build
```

On Windows, the generated executable may be located inside the build directory depending on the CMake generator. If your existing workflow produces `calclang.exe` in the project root, use that executable in the following commands.

### 3. Run a CalcLang Program

```bash
calclang.exe tests/comprehensive_test.cl
```

### 4. Analyze Tokens

```bash
calclang.exe --tokens tests/comprehensive_test.cl
```

### 5. Start the Web IDE

```bash
python ui/server.py
```

Open your browser:

```text
http://127.0.0.1:8000/
```

## Error Handling

CalcLang identifies different categories of errors:

| Error Type | Example |
|---|---|
| Lexical Error | Invalid character |
| Syntax Error | Missing semicolon or unmatched parenthesis |
| Runtime Error | Division by zero |
| Semantic Error | Using an undefined variable |

Errors include line and column information to help users identify problems in their source code.

## Testing

The project includes test programs covering:

- Basic arithmetic operations
- Operator precedence
- Left and right associativity
- Unary operators
- Decimal calculations
- Variables and assignments
- Variable updates
- Parentheses
- Comments
- Lexical, syntax, and runtime errors

Run the comprehensive test file:

```bash
calclang.exe tests/comprehensive_test.cl
```

Run token analysis:

```bash
calclang.exe --tokens tests/comprehensive_test.cl
```

See [Testing Report](docs/06_Testing_Report.md) for the test cases and expected results.



## Documentation

Detailed project documentation is available in the `docs/` directory.

| Document | Description |
|---|---|
| Project Overview | Problem statement, objectives, and scope |
| Language Specification | Tokens, syntax, and language rules |
| Compiler Design | Architecture and scanner design |
| Grammar Analysis | Grammar transformation, FIRST, and FOLLOW |
| Parser and Evaluation | Recursive-descent parsing and evaluation |
| Testing Report | Test cases and results |
| User Guide | Build and execution instructions |
| Team Collaboration | Branching and teamwork workflow |

## Learning Outcomes

This project demonstrates key Compiler Construction concepts:

- **CLO-1:** Compiler phases and overall design workflow.
- **CLO-2:** Token definitions, regular expressions, and scanner design.
- **CLO-3:** Grammar design, precedence, associativity, and left-recursion elimination.
- **CLO-4:** FIRST/FOLLOW sets, recursive-descent parsing, evaluation, and symbol-table management.
- **CLO-5:** Team collaboration, GitHub version control, and project management.

## Contributors

| Name | Role |
|---|---|
| [AyeshaImran] | 
| [AbeerAwais] | 
| [QandeelAsim] | 

**Course:** Compiler Construction  
**Instructor:** Mr.Arham  
**Department:** Computer Science  
**Faculty:** Faculty of Information Technology  

---

<p align="center">
  <strong>CalcLang — Understanding How Programming Languages Work</strong><br>
  Built as an academic Compiler Construction project.
</p>
