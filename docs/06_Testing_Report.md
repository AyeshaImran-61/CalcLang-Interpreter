# 6. Testing and Validation Report

## 6.1 Testing objectives

Testing is used to verify that the scanner recognizes the language's tokens, the parser accepts valid programs, expressions are evaluated using the specified precedence and associativity, variables are stored and retrieved correctly, and invalid programs produce appropriate diagnostics.

**Important:** The expected results below are test specifications. Mark a test as passed only after running it against the final submitted executable and recording the actual result.

## 6.2 Comprehensive test program

Save as `tests/comprehensive_test.cl`:

```text
# 1. Basic arithmetic
print 10 + 5;
print 10 - 5;
print 10 * 5;
print 10 / 5;

# 2. Operator precedence
print 2 + 3 * 4;
print (2 + 3) * 4;

# 3. Associativity
print 2 ^ 3 ^ 2;
print 10 - 3 - 2;

# 4. Unary operators
print -5;
print +5;
print -2 ^ 2;
print 2 ^ -2;

# 5. Decimal calculations
print 12.5 + 2.5;
print 10.5 / 2;

# 6. Variables
a = 10;
b = 20;
c = a + b;
print c;

# 7. Variable updates
a = a + 5;
print a;

# 8. Parentheses
print ((2 + 3) * (4 + 1));

# 9. Comments
# This is a comment
print 100;
```

Expected numeric output:

```text
15
5
50
2
14
20
512
5
-5
5
-4
0.25
15
5.25
30
15
25
100
```

Formatting may vary depending on the output formatter, but the numeric values and order should match.

## 6.3 Test-case matrix

| ID | Test purpose | Input / action | Expected result |
|---|---|---|---|
| T01 | Addition | `print 10 + 5;` | `15` |
| T02 | Subtraction | `print 10 - 5;` | `5` |
| T03 | Multiplication | `print 10 * 5;` | `50` |
| T04 | Division | `print 10 / 5;` | `2` |
| T05 | Precedence | `print 2 + 3 * 4;` | `14` |
| T06 | Parentheses | `print (2 + 3) * 4;` | `20` |
| T07 | Right-associative power | `print 2 ^ 3 ^ 2;` | `512` |
| T08 | Left-associative subtraction | `print 10 - 3 - 2;` | `5` |
| T09 | Unary precedence | `print -2 ^ 2;` | `-4` |
| T10 | Negative exponent | `print 2 ^ -2;` | `0.25` |
| T11 | Decimal values | `print 12.5 + 2.5;` | `15` |
| T12 | Variable assignment | `x = 10; print x;` | `10` |
| T13 | Variable update | `x = 10; x = x + 5; print x;` | `15` |
| T14 | Comments | `# comment` followed by `print 100;` | `100` |
| T15 | Lexical error | `print 10 @ 5;` | Lexical diagnostic |
| T16 | Syntax error | `x = 10` | Missing-terminator syntax diagnostic |
| T17 | Runtime error | `print 10 / 0;` | Division-by-zero diagnostic |
| T18 | Undefined variable | `print unknown;` | Undefined-variable diagnostic |

## 6.4 Error test files

### Lexical error

```text
print 10 @ 5;
```

Expected: the scanner reports the unsupported `@` character with a source location.

### Syntax error

```text
x = 10
print x;
```

Expected: the parser reports that the assignment statement is missing its required semicolon before the next statement.

### Division by zero

```text
print 10 / 0;
```

Expected: a runtime error for division by zero.

### Undefined variable

```text
print unknown;
```

Expected: a runtime error identifying the undefined variable.

## 6.5 Command-line test procedure

Run the comprehensive program:

```powershell
.\calclang.exe .\tests\comprehensive_test.cl
```

Inspect tokens:

```powershell
.\calclang.exe --tokens .\tests\comprehensive_test.cl
```

Run each error program separately and capture the actual diagnostics.

## 6.6 Test evidence to attach

Add genuine screenshots or terminal captures for:

1. Successful comprehensive test.
2. Token table for a short program.
3. Correct precedence and associativity results.
4. Variable assignment and update.
5. Lexical error.
6. Syntax error.
7. Division-by-zero runtime error.
8. Undefined-variable runtime error.
9. Browser IDE showing a successful run.

## 6.7 Results table for final submission

Complete this table after executing the tests:

| Test ID | Expected result | Actual result | Status |
|---|---|---|---|
| T01–T14 | As specified above | [Record actual result] | [Pass/Fail] |
| T15 | Lexical diagnostic | [Record actual result] | [Pass/Fail] |
| T16 | Syntax diagnostic | [Record actual result] | [Pass/Fail] |
| T17 | Division-by-zero diagnostic | [Record actual result] | [Pass/Fail] |
| T18 | Undefined-variable diagnostic | [Record actual result] | [Pass/Fail] |

Do not mark tests as passed based only on expected output. Record the result produced by the final executable.
