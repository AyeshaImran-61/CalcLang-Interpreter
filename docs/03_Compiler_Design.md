# 3. Compiler Design and Scanner

## 3.1 Architecture

CalcLang is implemented as an interpreter with a scanner, parser, and symbol table.

```mermaid
flowchart TD
    A["Source characters"] --> B["Scanner"]
    B --> C["Tokens with line and column"]
    C --> D["Parser"]
    D --> E["Expression evaluation"]
    E <--> F["Symbol table"]
    E --> G["Output"]
    B --> X["Lexical diagnostics"]
    D --> Y["Syntax diagnostics"]
    E --> Z["Runtime diagnostics"]
```

## 3.2 Main components

### Scanner

The scanner reads the source text character by character and groups characters into lexemes. It classifies each lexeme as a token and records its source line and column.

### Token representation

A token contains:

- Token type.
- Original lexeme.
- Source line.
- Source column.

The token type is represented by the `TokenType` enumeration in the implementation.

### Parser

The parser consumes tokens and checks whether they follow the language grammar. Its recursive-descent functions correspond to grammar non-terminals and evaluate expressions as parsing proceeds.

### Symbol table

The symbol table stores variable names and their numeric values. The implementation uses an unordered map from strings to doubles. Assignment inserts or updates a mapping; variable lookup reports an error if no mapping exists.

### Main program

The main program reads the command-line arguments, loads the source file, invokes the scanner/parser, and reports errors. The token-inspection option prints the scanner's token output without executing the program.

## 3.3 Scanner operation

The scanner follows a repeated recognition process:

1. Skip whitespace.
2. Skip a comment when `#` is encountered.
3. Recognize a number when a digit begins the next lexeme.
4. Recognize an identifier when a letter or underscore begins the next lexeme.
5. Convert the complete lexeme `print` into the `PRINT` token.
6. Recognize one-character operators and punctuation.
7. Report an invalid character as a lexical error.
8. Emit an end-of-file token when the input is exhausted.

## 3.4 DFA concept for identifiers

The following simplified DFA recognizes identifiers:

```mermaid
stateDiagram-v2
    [*] --> Start
    Start --> Identifier: letter or _
    Identifier --> Identifier: letter / digit / _
    Identifier --> [*]: other character (retract / finish token)
```

Regular expression:

```text
[A-Za-z_][A-Za-z0-9_]*
```

The first character must be a letter or underscore. Subsequent characters may also contain digits.

## 3.5 DFA concept for numeric literals

```mermaid
stateDiagram-v2
    [*] --> Start
    Start --> Integer: digit
    Integer --> Integer: digit
    Integer --> DecimalPoint: .
    DecimalPoint --> Fraction: digit
    Fraction --> Fraction: digit
    Integer --> [*]: delimiter / finish integer
    Fraction --> [*]: delimiter / finish number
```

Regular expression:

```text
[0-9]+(\.[0-9]+)?
```

The diagram represents the intended integer/decimal recognition path. The implementation's exact acceptance and error behavior should be confirmed using the scanner tests.

## 3.6 Operator and punctuation recognition

The operators and punctuation used by CalcLang are single-character tokens:

```text
+  -  *  /  ^  =  (  )  ;
```

The scanner recognizes these symbols directly and assigns the corresponding token type.

## 3.7 Error handling

A lexical error occurs when the scanner encounters a character or lexeme that cannot be classified according to the language's lexical rules. The error should identify the offending location using line and column information.

Example:

```text
print 10 @ 5;
```

The `@` character is not part of the CalcLang token set.

## 3.8 Compiler workflow diagram

```mermaid
flowchart TD
    A["Start"] --> B["Read source file"]
    B --> C["Scan characters"]
    C --> D{"Valid tokens?"}
    D -- No --> E["Report lexical error"]
    D -- Yes --> F["Parse statement"]
    F --> G{"Grammar valid?"}
    G -- No --> H["Report syntax error"]
    G -- Yes --> I["Evaluate expression"]
    I --> J{"Runtime valid?"}
    J -- No --> K["Report runtime error"]
    J -- Yes --> L["Update symbol table / print"]
    L --> M{"More statements?"}
    M -- Yes --> F
    M -- No --> N["Finish"]
```

## 3.9 Design limitation

The current implementation evaluates expressions while parsing them. It does not create an abstract syntax tree, perform a separate optimization pass, or generate machine code. This is appropriate for the project's interpreter scope and should be described accurately during the presentation.
