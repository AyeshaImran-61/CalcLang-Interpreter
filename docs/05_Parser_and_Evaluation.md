# 5. Recursive-Descent Parser and Expression Evaluation

## 5.1 Parsing strategy

CalcLang uses a hand-written recursive-descent parser. Each grammar non-terminal is represented by a parsing function or a corresponding loop. The parser reads tokens from the scanner and validates the order in which they appear.

Unlike a parser that builds an abstract syntax tree, this implementation evaluates expressions during parsing. Each expression function returns a numeric value to its caller.

## 5.2 Statement forms

Two statement forms are supported:

```text
identifier = expression;
print expression;
```

An assignment parses the identifier, assignment operator, expression, and required semicolon. The evaluated value is stored in the symbol table.

A print statement parses the keyword, expression, and required semicolon, then displays the evaluated value.

## 5.3 Expression parsing

The parser handles addition and subtraction at the expression level:

```text
Expression → Term ExpressionRest
```

The repeated `+` and `-` operations are processed from left to right. This gives left associativity.

For example:

```text
10 - 3 - 2
```

is evaluated as:

```text
(10 - 3) - 2 = 5
```

## 5.4 Term parsing

Multiplication and division are handled below addition and subtraction:

```text
Term → Unary TermRest
```

The parser processes `*` and `/` from left to right. This gives them higher precedence than addition and subtraction.

For example:

```text
2 + 3 * 4
```

is evaluated as:

```text
2 + (3 * 4) = 14
```

## 5.5 Unary and exponentiation parsing

Unary plus and minus are handled by the unary parsing rule. Exponentiation is handled by the power rule.

The intended behavior is:

| Expression | Result |
|---|---:|
| `-5` | -5 |
| `+5` | 5 |
| `-2 ^ 2` | -4 |
| `2 ^ -2` | 0.25 |
| `2 ^ 3 ^ 2` | 512 |

The implementation uses `std::pow` for exponentiation. Invalid or non-finite results should be checked and reported as runtime errors.

## 5.6 Primary expressions

Primary expressions include:

- Numeric literals.
- Variable references.
- Parenthesized expressions.

Parentheses allow a user to override normal precedence:

```text
(2 + 3) * 4
```

The parenthesized expression is evaluated before the multiplication.

## 5.7 Symbol table

The symbol table maps variable identifiers to numeric values.

Conceptually:

```text
SymbolTable = {
    "a" : 10.0,
    "b" : 20.0,
    "total" : 30.0
}
```

The actual implementation uses an unordered map with string keys and double values.

### Assignment

```text
a = 10;
```

The symbol table stores the mapping `a → 10`.

### Update

```text
a = a + 5;
```

The parser looks up the existing value of `a`, evaluates the expression, and updates the mapping.

### Lookup

```text
print a;
```

The parser retrieves the stored value. If the variable does not exist, the interpreter reports an undefined-variable runtime error.

## 5.8 Runtime checks

The interpreter should detect at least:

1. Division by zero.
2. Use of an undefined variable.
3. Invalid or non-finite exponentiation results, where checked by the implementation.

## 5.9 Error categories

| Error type | Detected by | Example |
|---|---|---|
| Lexical error | Scanner | Unsupported character |
| Syntax error | Parser | Missing semicolon or unmatched parenthesis |
| Runtime error | Evaluation / symbol table | Division by zero or undefined variable |

## 5.10 Complexity discussion

For a source file containing n characters, scanning is generally linear in the input length, O(n), because each character is examined a bounded number of times. Parsing is generally linear in the number of tokens for this expression grammar, assuming constant-time token access and symbol-table operations. Average symbol-table lookup and update are O(1), although unordered-map worst-case behavior can be higher.
