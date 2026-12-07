# 2. CalcLang Language Specification

## 2.1 Language conventions

- Source files use the `.cl` extension.
- Identifiers are case-sensitive.
- Numeric values are represented using C++ `double`.
- Statements must end with a semicolon.
- Whitespace separates tokens but is otherwise ignored.
- A `#` begins a single-line comment.
- Variables must be assigned before they are read.
- Assignment creates a variable if it does not already exist and updates it otherwise.

## 2.2 Character classes

| Class | Definition |
|---|---|
| Letter | `A-Z` or `a-z` |
| Digit | `0-9` |
| Underscore | `_` |
| Whitespace | Space, tab, carriage return, newline |
| Comment start | `#` |

## 2.3 Token categories

| Token type | Lexeme examples | Description |
|---|---|---|
| `NUMBER` | `10`, `12.5`, `0.75` | Numeric literal |
| `IDENTIFIER` | `x`, `total`, `_value2` | Variable name |
| `PRINT` | `print` | Output keyword |
| `PLUS` | `+` | Addition / unary plus |
| `MINUS` | `-` | Subtraction / unary minus |
| `MULTIPLY` | `*` | Multiplication |
| `DIVIDE` | `/` | Division |
| `POWER` | `^` | Exponentiation |
| `ASSIGN` | `=` | Assignment |
| `LPAREN` | `(` | Left parenthesis |
| `RPAREN` | `)` | Right parenthesis |
| `SEMICOLON` | `;` | Statement terminator |
| `END_OF_FILE` | — | End of source input |

Comments and whitespace are ignored by the parser. The scanner may emit an end-of-file token to mark the end of the token stream.

## 2.4 Regular-expression specification

The following regular expressions describe the intended token patterns.

| Token | Regular expression |
|---|---|
| Identifier | `[A-Za-z_][A-Za-z0-9_]*` |
| Integer part | `[0-9]+` |
| Decimal number | `[0-9]+(\.[0-9]+)?` |
| Print keyword | `print` |
| Whitespace | `[ \t\r\n]+` |
| Comment | `#[^\r\n]*` |
| Addition | `\+` |
| Subtraction | `-` |
| Multiplication | `\*` |
| Division | `/` |
| Power | `\^` |
| Assignment | `=` |
| Left parenthesis | `\(` |
| Right parenthesis | `\)` |
| Semicolon | `;` |

**Keyword rule:** The scanner first recognizes an identifier-shaped lexeme and then checks whether its complete lexeme is the reserved word `print`. Thus `print` is a keyword, while `printer` is an identifier.

The decimal-number expression above allows an integer or a decimal with digits on both sides of the decimal point. Confirm that this matches the exact behavior of the submitted scanner.

## 2.5 Statement syntax

CalcLang supports two statement forms:

```text
identifier = expression;
print expression;
```

Examples:

```text
score = 95;
score = score + 5;
print score;
```

## 2.6 Comments

A comment begins with `#` and continues to the end of the line.

```text
# This is a comment
value = 25; # This is also a comment
print value;
```

## 2.7 Operator precedence and associativity

The language uses the following precedence, from highest to lowest:

| Level | Operators / construct | Associativity |
|---:|---|---|
| 1 | Parentheses | Grouping |
| 2 | `^` | Right-to-left |
| 3 | Unary `+`, unary `-` | Prefix |
| 4 | `*`, `/` | Left-to-right |
| 5 | `+`, `-` | Left-to-right |

Examples:

| Expression | Interpretation | Result |
|---|---|---:|
| `2 + 3 * 4` | `2 + (3 * 4)` | 14 |
| `(2 + 3) * 4` | `(2 + 3) * 4` | 20 |
| `2 ^ 3 ^ 2` | `2 ^ (3 ^ 2)` | 512 |
| `10 - 3 - 2` | `(10 - 3) - 2` | 5 |
| `-2 ^ 2` | `-(2 ^ 2)` | -4 |
| `2 ^ -2` | `2 ^ (-2)` | 0.25 |

## 2.8 Semantic rules

1. Assignment evaluates the right-hand expression and stores the result under the target identifier.
2. A variable reference retrieves the variable's previously assigned value.
3. Reading an undefined variable causes a runtime error.
4. `print` evaluates its expression and writes the resulting value.
5. Division by zero causes a runtime error.
6. Exponentiation uses numeric exponentiation; invalid or non-finite results should be handled as runtime errors by the implementation.
7. Each source statement is processed in program order.
