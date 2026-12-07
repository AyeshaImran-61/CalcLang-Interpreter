
#include "parser.h"

#include <cmath>
#include <iomanip>
#include <sstream>

// -------------------- Error Classes --------------------

SyntaxError::SyntaxError(const std::string& message, int line, int column)
    : std::runtime_error(message), line(line), column(column) {}

int SyntaxError::getLine() const {
    return line;
}

int SyntaxError::getColumn() const {
    return column;
}

RuntimeError::RuntimeError(const std::string& message, int line, int column)
    : std::runtime_error(message), line(line), column(column) {}

int RuntimeError::getLine() const {
    return line;
}

int RuntimeError::getColumn() const {
    return column;
}

// -------------------- Parser Constructor --------------------

Parser::Parser(const std::vector<Token>& tokens,
               SymbolTable& symbols,
               std::ostream& output)
    : tokens(tokens), current(0), symbols(symbols), output(output) {}

// -------------------- Token Navigation --------------------

const Token& Parser::peek() const {
    return tokens[current];
}

const Token& Parser::previous() const {
    return tokens[current - 1];
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) {
        return type == TokenType::END_OF_FILE;
    }

    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        if (!isAtEnd()) {
            current++;
        }
        return true;
    }

    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        Token token = peek();

        if (!isAtEnd()) {
            current++;
        }

        return token;
    }

    error(peek(), message);
}

[[noreturn]] void Parser::error(
    const Token& token,
    const std::string& message
) const {
    throw SyntaxError(message, token.line, token.column);
}

// -------------------- Program and Statements --------------------

void Parser::parseProgram() {
    while (!isAtEnd()) {
        parseStatement();
    }
}

void Parser::parseStatement() {

    // Assignment: identifier = expression ;
    if (check(TokenType::IDENTIFIER)) {

        Token name = consume(
            TokenType::IDENTIFIER,
            "Expected variable name."
        );

        consume(
            TokenType::ASSIGN,
            "Expected '=' after variable name."
        );

        double value = parseExpression();

        consume(
            TokenType::SEMICOLON,
            "Expected ';' after assignment."
        );

        // Save the variable only after the statement is valid.
        symbols.set(name.lexeme, value);

        return;
    }

    // Print statement: print expression ;
    if (match(TokenType::PRINT)) {

        double value = parseExpression();

        consume(
            TokenType::SEMICOLON,
            "Expected ';' after print expression."
        );

        output << std::setprecision(15) << value << '\n';

        return;
    }

    error(peek(), "Expected an assignment or print statement.");
}

// -------------------- Expression Parsing --------------------

// Expression -> Term { (+ | -) Term }
double Parser::parseExpression() {

    double value = parseTerm();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {

        Token operation = peek();
        current++;

        double right = parseTerm();

        if (operation.type == TokenType::PLUS) {
            value += right;
        } else {
            value -= right;
        }
    }

    return value;
}

// Term -> Unary { (* | /) Unary }
double Parser::parseTerm() {

    double value = parseUnary();

    while (check(TokenType::MULTIPLY) ||
           check(TokenType::DIVIDE)) {

        Token operation = peek();
        current++;

        double right = parseUnary();

        if (operation.type == TokenType::MULTIPLY) {
            value *= right;
        } else {

            if (right == 0.0) {
                throw RuntimeError(
                    "Division by zero is not allowed.",
                    operation.line,
                    operation.column
                );
            }

            value /= right;
        }
    }

    return value;
}

// Unary -> + Unary | - Unary | Power
double Parser::parseUnary() {

    if (match(TokenType::PLUS)) {
        return parseUnary();
    }

    if (match(TokenType::MINUS)) {
        return -parseUnary();
    }

    return parsePower();
}

// Power -> Primary [ ^ Unary ]
// This makes exponentiation right-associative.
double Parser::parsePower() {

    double base = parsePrimary();

    if (match(TokenType::POWER)) {

        Token operation = previous();
        double exponent = parseUnary();

        double result = std::pow(base, exponent);

        if (!std::isfinite(result)) {
            throw RuntimeError(
                "Invalid or out-of-range exponentiation result.",
                operation.line,
                operation.column
            );
        }

        return result;
    }

    return base;
}

// Primary -> number | identifier | ( expression )
double Parser::parsePrimary() {

    // Numeric literal
    if (match(TokenType::NUMBER)) {

        try {
            return std::stod(previous().lexeme);
        } catch (...) {
            error(previous(), "Invalid numeric literal.");
        }
    }

    // Variable lookup
    if (match(TokenType::IDENTIFIER)) {

        Token name = previous();

        try {
            return symbols.get(name.lexeme);
        } catch (const std::runtime_error&) {
            throw RuntimeError(
                "Undefined variable: " + name.lexeme,
                name.line,
                name.column
            );
        }
    }

    // Parenthesized expression
    if (match(TokenType::LPAREN)) {

        double value = parseExpression();

        consume(
            TokenType::RPAREN,
            "Expected ')' after expression."
        );

        return value;
    }

    error(peek(), "Expected a number, variable, or parenthesized expression.");
}
