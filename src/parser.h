
#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include "symbol_table.h"

#include <stdexcept>
#include <vector>
#include <string>
#include <iostream>

class SyntaxError : public std::runtime_error {
private:
    int line;
    int column;

public:
    SyntaxError(const std::string& message, int line, int column);

    int getLine() const;
    int getColumn() const;
};

class RuntimeError : public std::runtime_error {
private:
    int line;
    int column;

public:
    RuntimeError(const std::string& message, int line, int column);

    int getLine() const;
    int getColumn() const;
};

class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    SymbolTable& symbols;
    std::ostream& output;

    const Token& peek() const;
    const Token& previous() const;
    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    Token consume(TokenType type, const std::string& message);

    void parseStatement();
    double parseExpression();
    double parseTerm();
    double parseUnary();
    double parsePower();
    double parsePrimary();

    [[noreturn]] void error(const Token& token,
                            const std::string& message) const;

public:
    Parser(const std::vector<Token>& tokens,
           SymbolTable& symbols,
           std::ostream& output);

    void parseProgram();
};

#endif
