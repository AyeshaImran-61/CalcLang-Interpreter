
#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    NUMBER,
    IDENTIFIER,
    PRINT,

    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    POWER,

    ASSIGN,
    LPAREN,
    RPAREN,
    SEMICOLON,

    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;

    Token(TokenType tokenType,
          const std::string& tokenLexeme,
          int tokenLine,
          int tokenColumn)
        : type(tokenType),
          lexeme(tokenLexeme),
          line(tokenLine),
          column(tokenColumn) {
    }
};

inline std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::NUMBER:     return "NUMBER";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::PRINT:      return "PRINT";

        case TokenType::PLUS:       return "PLUS";
        case TokenType::MINUS:      return "MINUS";
        case TokenType::MULTIPLY:   return "MULTIPLY";
        case TokenType::DIVIDE:     return "DIVIDE";
        case TokenType::POWER:      return "POWER";

        case TokenType::ASSIGN:     return "ASSIGN";
        case TokenType::LPAREN:     return "LPAREN";
        case TokenType::RPAREN:     return "RPAREN";
        case TokenType::SEMICOLON:  return "SEMICOLON";

        case TokenType::END_OF_FILE: return "EOF";
    }

    return "UNKNOWN";
}

#endif
