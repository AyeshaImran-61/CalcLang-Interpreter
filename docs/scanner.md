
# CalcLang Lexical Analyzer

## 1. Objective

The lexical analyzer converts the CalcLang source program
into a stream of tokens using a manually implemented
Deterministic Finite Automaton (DFA).

## 2. Scanner Design

The scanner processes source characters sequentially.

It uses:
- Current input position
- Current line and column
- Token start position
- DFA-based character recognition
- Maximal munch token recognition

## 3. Token Categories

NUMBER
IDENTIFIER
PRINT
PLUS
MINUS
MULTIPLY
DIVIDE
POWER
ASSIGN
LPAREN
RPAREN
SEMICOLON
EOF

## 4. Regular Expressions

NUMBER:
[0-9]+(\.[0-9]+)?

IDENTIFIER:
[A-Za-z_][A-Za-z0-9_]*

WHITESPACE:
[ \t\r\n]+

COMMENT:
#[^\n]*

PRINT:
print

## 5. DFA Recognition

### Number DFA

q0 -- digit --> q1
q1 -- digit --> q1
q1 -- decimal point --> q2
q2 -- digit --> q3
q3 -- digit --> q3

q1 and q3 are accepting states.

q2 requires a digit to continue.

### Identifier DFA

q0 -- letter or underscore --> q1
q1 -- letter/digit/underscore --> q1

q1 is an accepting state.

The accepted lexeme is checked against reserved keywords.

### Operators

Single-character operators and punctuation
are recognized through direct DFA transitions.

## 6. Error Handling

The scanner detects:
- Invalid characters
- Malformed decimal numbers

Errors include line and column information.

## 7. Testing

The scanner is tested with:
- Valid token sequences
- Integer and decimal numbers
- Identifiers and keywords
- Operators and punctuation
- Whitespace and comments
- Invalid characters
- Malformed numbers

## 8. Implementation

Language: C++17

Implementation:
- token.h
- scanner.h
- scanner.cpp
- main.cpp

The scanner is implemented manually without
Lex/Flex or a regular-expression library.
