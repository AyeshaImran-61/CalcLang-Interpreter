# 4. Grammar Analysis

## 4.1 Purpose

A formal grammar defines the valid structure of CalcLang programs. The initial expression grammar is rewritten to remove left recursion so that it can be implemented using recursive-descent parsing.

Terminals include:

```text
id  number  print  =  +  -  *  /  ^  (  )  ;
```

`ε` represents the empty string, and `$` represents end of input.

## 4.2 Original grammar

```text
Program       → StatementList
StatementList → Statement StatementList | ε
Statement     → id = Expression ;
              | print Expression ;

Expression    → Expression + Term
              | Expression - Term
              | Term

Term          → Term * Unary
              | Term / Unary
              | Unary

Unary         → + Unary
              | - Unary
              | Power

Power         → Primary ^ Unary
              | Primary

Primary       → number
              | id
              | ( Expression )
```

## 4.3 Left-recursion issue

A production is immediately left-recursive when a non-terminal appears as the first symbol on its own right-hand side.

For example:

```text
Expression → Expression + Term
           | Expression - Term
           | Term
```

The production begins with `Expression` again. A straightforward recursive-descent function for this rule would call itself before consuming input, potentially causing infinite recursion.

The same issue occurs in `Term`.

## 4.4 Transformed grammar

The transformed grammar replaces left-recursive repetition with tail non-terminals:

```text
Program        → StatementList

StatementList  → Statement StatementList
               | ε

Statement      → id = Expression ;
               | print Expression ;

Expression     → Term ExpressionRest

ExpressionRest → + Term ExpressionRest
               | - Term ExpressionRest
               | ε

Term           → Unary TermRest

TermRest       → * Unary TermRest
               | / Unary TermRest
               | ε

Unary          → + Unary
               | - Unary
               | Power

Power          → Primary PowerRest

PowerRest      → ^ Unary
               | ε

Primary        → number
               | id
               | ( Expression )
```

## 4.5 Why exponentiation is right-associative

The rule:

```text
Power     → Primary PowerRest
PowerRest → ^ Unary | ε
```

allows the exponent to be parsed as a `Unary`, which can itself contain a `Power`. Consequently:

```text
2 ^ 3 ^ 2
```

is interpreted as:

```text
2 ^ (3 ^ 2)
```

The unary rule also supports the intended examples:

```text
-2 ^ 2  →  -(2 ^ 2)  → -4
2 ^ -2  →  2 ^ (-2)  → 0.25
```

## 4.6 FIRST sets

FIRST(X) is the set of terminals that can begin strings derived from non-terminal X. If X can derive the empty string, ε is included.

```text
FIRST(Program)        = { id, print }
FIRST(StatementList)  = { id, print, ε }
FIRST(Statement)      = { id, print }
FIRST(Expression)     = { +, -, number, id, ( }
FIRST(ExpressionRest) = { +, -, ε }
FIRST(Term)           = { +, -, number, id, ( }
FIRST(TermRest)       = { *, /, ε }
FIRST(Unary)          = { +, -, number, id, ( }
FIRST(Power)          = { number, id, ( }
FIRST(PowerRest)      = { ^, ε }
FIRST(Primary)        = { number, id, ( }
```

## 4.7 FOLLOW sets

FOLLOW(X) is the set of terminals that may appear immediately to the right of non-terminal X in a sentential form. `$` marks the end of input.

```text
FOLLOW(Program)        = { $ }
FOLLOW(StatementList)  = { $ }
FOLLOW(Statement)      = { id, print, $ }
FOLLOW(Expression)     = { ;, ) }
FOLLOW(ExpressionRest) = { ;, ) }
FOLLOW(Term)           = { +, -, ;, ) }
FOLLOW(TermRest)       = { +, -, ;, ) }
FOLLOW(Unary)          = { *, /, +, -, ;, ) }
FOLLOW(Power)          = { *, /, +, -, ;, ) }
FOLLOW(PowerRest)      = { *, /, +, -, ;, ) }
FOLLOW(Primary)        = { ^, *, /, +, -, ;, ) }
```

## 4.8 Predictive parsing considerations

For each optional repetition non-terminal, the parser chooses between its continuation and ε based on the lookahead token.

- `ExpressionRest` continues on `+` or `-`; it ends when the lookahead is in FOLLOW(ExpressionRest).
- `TermRest` continues on `*` or `/`; it ends when the lookahead is in FOLLOW(TermRest).
- `PowerRest` continues on `^`; it ends when the lookahead is in FOLLOW(PowerRest).
- `StatementList` parses another statement when the lookahead begins a statement and ends at EOF.

## 4.9 Grammar-to-code correspondence

| Grammar symbol | Typical parser function |
|---|---|
| `Program` / `StatementList` | `parseProgram` / statement loop |
| `Statement` | `parseStatement` |
| `Expression` | `parseExpression` |
| `ExpressionRest` | Loop handling `+` and `-` |
| `Term` | `parseTerm` |
| `TermRest` | Loop handling `*` and `/` |
| `Unary` | `parseUnary` |
| `Power` / `PowerRest` | `parsePower` |
| `Primary` | `parsePrimary` |

The exact function names should be checked against the final submitted source before submission.
