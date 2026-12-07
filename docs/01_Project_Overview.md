# 1. Project Overview

## 1.1 Project title

**CalcLang: A Scanner and Recursive-Descent Interpreter for a Calculator Language**

## 1.2 Introduction

CalcLang is a small, custom-designed calculator language implemented using C++17. The project demonstrates how a programming language implementation processes source code, beginning with character-level scanning and continuing through syntax analysis and expression evaluation.

The system accepts source programs containing arithmetic expressions, variable assignments, and output statements. It identifies lexical units, validates statement and expression structure using a hand-written recursive-descent parser, and evaluates valid expressions.

A browser-based IDE provides a convenient interface for writing programs, executing them, inspecting tokens, and viewing diagnostics.

## 1.3 Problem statement

The project addresses the problem of designing and implementing a small programming language and its interpreter. The implementation must recognize a defined set of tokens, validate source programs against a formal grammar, apply operator precedence and associativity correctly, store variable values, evaluate expressions, and report invalid input clearly.

## 1.4 Aim

To design and implement a calculator-oriented language interpreter that demonstrates the fundamental phases and techniques studied in Compiler Construction.

## 1.5 Objectives

1. Define the lexical structure and syntax of CalcLang.
2. Design token categories and regular-expression specifications.
3. Implement a scanner that converts source characters into tokens.
4. Design an expression grammar with explicit precedence and associativity.
5. eliminate left recursion and prepare the grammar for recursive-descent parsing.
6. Calculate FIRST and FOLLOW sets for the transformed grammar.
7. Implement a hand-written recursive-descent parser.
8. Evaluate expressions and maintain variable values in a symbol table.
9. Detect and report lexical, syntax, and runtime errors.
10. Provide command-line execution and a browser-based IDE.

## 1.6 Scope

### Included

- Numeric literals, including decimal values.
- Identifiers and case-sensitive variables.
- Assignment and variable updates.
- `print` statements.
- Addition, subtraction, multiplication, division, and exponentiation.
- Parenthesized expressions.
- Unary plus and minus.
- Single-line comments beginning with `#`.
- Semicolon-terminated statements.
- Multiple statements in one source file.
- Token inspection and source-location diagnostics.

### Not included in the current version

- User-defined functions.
- Conditional statements and loops.
- Arrays, strings, and complex data types.
- Static type checking.
- Abstract syntax tree generation.
- Machine-code generation or native compilation.
- Persistent variables between separate program executions.

These exclusions keep the language focused on the required compiler-construction concepts.

## 1.7 Intended users

The primary users are students and instructors who want to examine a compact implementation of scanning, grammar-based parsing, and interpretation. The IDE also allows users to experiment with the language without manually invoking the executable for every program.

## 1.8 Development technology

| Component | Technology |
|---|---|
| Interpreter | C++17 |
| Scanner | Hand-written lexical scanner |
| Parser | Recursive-descent parser |
| Variable storage | C++ unordered map-based symbol table |
| Build system | CMake |
| Local web server | Python standard library HTTP server |
| Browser interface | HTML, CSS, JavaScript |

## 1.9 Expected outcome

The expected outcome is a working interpreter that accepts valid CalcLang programs, evaluates expressions according to the defined grammar, prints results, and reports invalid input with useful diagnostics. The project also provides a browser-based interface for interacting with the interpreter.
