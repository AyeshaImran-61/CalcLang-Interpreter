
# CalcLang System Workflow

```mermaid
flowchart TD
    A([Start]) --> B[Read CalcLang Source Program]
    B --> C[Initialize Scanner]
    C --> D[Scan Characters Using DFA]
    D --> E[Generate Token Stream]
    E --> F{Lexical Error?}
    F -->|Yes| G[Display Lexical Error]
    G --> Z([End])
    F -->|No| H[Initialize Recursive-Descent Parser]
    H --> I[Parse Program and Statements]
    I --> J{Syntax Error?}
    J -->|Yes| K[Display Syntax Error]
    K --> Z
    J -->|No| L[Check Variables and Assignments]
    L --> M{Semantic Error?}
    M -->|Yes| N[Display Semantic Error]
    N --> Z
    M -->|No| O[Evaluate Expressions]
    O --> P[Update Symbol Table]
    P --> Q{Print Statement?}
    Q -->|Yes| R[Display Result]
    Q -->|No| S{More Statements?}
    R --> S
    S -->|Yes| I
    S -->|No| T[Display Successful Completion]
    T --> Z
```
