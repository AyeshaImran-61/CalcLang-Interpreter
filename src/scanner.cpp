
#include "scanner.h"

#include <cctype>
#include <utility>

LexicalError::LexicalError(
    const std::string& message,
    int errorLine,
    int errorColumn
)
    : std::runtime_error(message),
      line(errorLine),
      column(errorColumn) {
}

int LexicalError::getLine() const {
    return line;
}

int LexicalError::getColumn() const {
    return column;
}

Scanner::Scanner(const std::string& sourceCode)
    : source(sourceCode) {
}

bool Scanner::isAtEnd() const {
    return current >= source.length();
}

char Scanner::peek() const {
    if (isAtEnd()) {
        return '\0';
    }

    return source[current];
}

char Scanner::peekNext() const {
    if (current + 1 >= source.length()) {
        return '\0';
    }

    return source[current + 1];
}

char Scanner::advance() {
    char ch = source[current++];

    if (ch == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }

    return ch;
}

bool Scanner::match(char expected) {
    if (isAtEnd() || peek() != expected) {
        return false;
    }

    advance();
    return true;
}

void Scanner::addToken(TokenType type) {
    std::string lexeme = source.substr(
        current - (column - startColumn),
        column - startColumn
    );

    tokens.emplace_back(
        type,
        lexeme,
        startLine,
        startColumn
    );
}

void Scanner::addToken(
    TokenType type,
    const std::string& lexeme
) {
    tokens.emplace_back(
        type,
        lexeme,
        startLine,
        startColumn
    );
}

// Ignore spaces, tabs, newlines and comments.
void Scanner::skipWhitespaceAndComments() {

    while (!isAtEnd()) {

        char ch = peek();

        if (ch == ' ' || ch == '\r' || ch == '\t') {
            advance();
        }

        else if (ch == '\n') {
            advance();
        }

        else if (ch == '#') {

            // Ignore comment until the end of the line.
            while (!isAtEnd() && peek() != '\n') {
                advance();
            }
        }

        else {
            break;
        }
    }
}

// DFA-based number recognition.
void Scanner::scanNumber() {

    // State q1: one or more digits.
    while (std::isdigit(
        static_cast<unsigned char>(peek())
    )) {
        advance();
    }

    // State q2: decimal point detected.
    if (peek() == '.') {

        advance();

        // A decimal point must be followed by a digit.
        if (!std::isdigit(
            static_cast<unsigned char>(peek())
        )) {
            throw LexicalError(
                "Invalid number: digit expected after decimal point.",
                line,
                column
            );
        }

        // State q3: consume decimal digits.
        while (std::isdigit(
            static_cast<unsigned char>(peek())
        )) {
            advance();
        }
    }

    std::string number = source.substr(
        current - (column - startColumn),
        column - startColumn
    );

    addToken(TokenType::NUMBER, number);
}

// DFA-based identifier and keyword recognition.
void Scanner::scanIdentifier() {

    // First character has already been consumed.
    // Accept letters, digits and underscores afterward.

    while (
        std::isalnum(
            static_cast<unsigned char>(peek())
        )
        || peek() == '_'
    ) {
        advance();
    }

    std::string identifier = source.substr(
        current - (column - startColumn),
        column - startColumn
    );

    if (identifier == "print") {
        addToken(TokenType::PRINT, identifier);
    } else {
        addToken(TokenType::IDENTIFIER, identifier);
    }
}

// Recognize one token using DFA transitions.
void Scanner::scanToken() {

    startLine = line;
    startColumn = column;

    char ch = advance();

    if (std::isdigit(
        static_cast<unsigned char>(ch)
    )) {
        scanNumber();
        return;
    }

    if (
        std::isalpha(
            static_cast<unsigned char>(ch)
        )
        || ch == '_'
    ) {
        scanIdentifier();
        return;
    }

    switch (ch) {

        case '+':
            addToken(TokenType::PLUS);
            break;

        case '-':
            addToken(TokenType::MINUS);
            break;

        case '*':
            addToken(TokenType::MULTIPLY);
            break;

        case '/':
            addToken(TokenType::DIVIDE);
            break;

        case '^':
            addToken(TokenType::POWER);
            break;

        case '=':
            addToken(TokenType::ASSIGN);
            break;

        case '(':
            addToken(TokenType::LPAREN);
            break;

        case ')':
            addToken(TokenType::RPAREN);
            break;

        case ';':
            addToken(TokenType::SEMICOLON);
            break;

        default:
            throw LexicalError(
                std::string("Unexpected character: '")
                    + ch + "'",
                startLine,
                startColumn
            );
    }
}

// Main scanner function.
std::vector<Token> Scanner::scanTokens() {

    while (!isAtEnd()) {

        skipWhitespaceAndComments();

        if (isAtEnd()) {
            break;
        }

        scanToken();
    }

    tokens.emplace_back(
        TokenType::END_OF_FILE,
        "",
        line,
        column
    );

    return tokens;
}
