
# CalcLang Grammar Specification

## 1. Terminals

id, number, print, =, +, -, *, /, ^, (, ), ;

## 2. Non-terminals

Program, StatementList, Statement, Expression,
ExpressionRest, Term, TermRest, Unary, Power,
PowerRest, Primary

## 3. Original Grammar (Before Transformation)

Program → StatementList

StatementList → Statement StatementList | ε

Statement → id = Expression ;
           | print Expression ;

Expression → Expression + Term
           | Expression - Term
           | Term

Term → Term * Unary
     | Term / Unary
     | Unary

Unary → + Unary
      | - Unary
      | Power

Power → Primary ^ Unary
      | Primary

Primary → number
        | id
        | ( Expression )

## 4. Final Grammar (Left Recursion Removed and Left Factored)

Program → StatementList

StatementList → Statement StatementList | ε

Statement → id = Expression ;
           | print Expression ;

Expression → Term ExpressionRest

ExpressionRest → + Term ExpressionRest
               | - Term ExpressionRest
               | ε

Term → Unary TermRest

TermRest → * Unary TermRest
         | / Unary TermRest
         | ε

Unary → + Unary
      | - Unary
      | Power

Power → Primary PowerRest

PowerRest → ^ Unary
          | ε

Primary → number
        | id
        | ( Expression )

## 5. Operator Precedence

Highest to lowest:

1. Parentheses
2. Exponentiation
3. Unary operators
4. Multiplication and division
5. Addition and subtraction

Exponentiation is right-associative.
Multiplication, division, addition and subtraction
are left-associative.

## 6. Grammar Properties

- No left recursion in the final grammar.
- Power production is left-factored.
- Epsilon alternatives are included.
- The final grammar is designed for LL(1) predictive parsing.
- Every expression is evaluated according to the specified
  precedence and associativity.
