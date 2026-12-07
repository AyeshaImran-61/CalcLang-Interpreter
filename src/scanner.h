
#ifndef SCANNER_H
#define SCANNER_H

#include "token.h"

#include <string>
#include <vector>
#include <stdexcept>

class LexicalError : public std::runtime_error {
private:
    int line;
    int column;

public:
    LexicalError(const std::string& message,
                 int errorLine,
                 int errorColumn);

    int getLine() const;
    int getColumn() const;
};

class Scanner {
private:
    std::string source;

    std::vector<Token> tokens;

    std::size_t current = 0;

    int line = 1;
    int column = 1;

    int startLine = 1;
    int startColumn = 1;

    char peek() const;
    char peekNext() const;

    char advance();

    bool isAtEnd() const;

    bool match(char expected);

    void skipWhitespaceAndComments();

    void scanToken();

    void scanNumber();

    void scanIdentifier();

    void addToken(TokenType type);

    void addToken(TokenType type,
                  const std::string& lexeme);

public:
    explicit Scanner(const std::string& sourceCode);

    std::vector<Token> scanTokens();
};

#endif
