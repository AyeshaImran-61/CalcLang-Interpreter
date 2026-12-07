
#include "scanner.h"
#include "parser.h"
#include "symbol_table.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

void displayTokens(const std::vector<Token>& tokens) {

    std::cout << std::left
              << std::setw(20) << "TOKEN TYPE"
              << std::setw(20) << "LEXEME"
              << std::setw(10) << "LINE"
              << "COLUMN\n";

    std::cout << std::string(60, '-') << '\n';

    for (const Token& token : tokens) {

        std::string lexeme = token.lexeme;

        if (token.type == TokenType::END_OF_FILE) {
            lexeme = "<EOF>";
        }

        std::cout << std::left
                  << std::setw(20) << tokenTypeToString(token.type)
                  << std::setw(20) << lexeme
                  << std::setw(10) << token.line
                  << token.column << '\n';
    }
}

int main(int argc, char* argv[]) {

    bool tokenMode = false;
    std::string filename;

    if (argc == 2) {
        filename = argv[1];
    }
    else if (argc == 3 && std::string(argv[1]) == "--tokens") {
        tokenMode = true;
        filename = argv[2];
    }
    else {
        std::cerr << "CalcLang Interpreter\n\n";
        std::cerr << "Usage:\n";
        std::cerr << "  calclang.exe <filename.cl>\n";
        std::cerr << "  calclang.exe --tokens <filename.cl>\n";
        return 1;
    }

    try {

        // Read source program
        std::ifstream file(filename);

        if (!file.is_open()) {
            std::cerr << "Error: Could not open file: "
                      << filename << '\n';
            return 1;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        std::string source = buffer.str();

        // Phase 1: Lexical Analysis
        Scanner scanner(source);
        std::vector<Token> tokens = scanner.scanTokens();

        // Optional scanner demonstration
        if (tokenMode) {
            displayTokens(tokens);
            return 0;
        }

        // Phase 2: Parsing and Evaluation
        SymbolTable symbols;
        Parser parser(tokens, symbols, std::cout);

        parser.parseProgram();

        return 0;
    }
    catch (const LexicalError& e) {

        std::cerr << "\nLEXICAL ERROR\n";
        std::cerr << "Line: " << e.getLine()
                  << ", Column: " << e.getColumn() << '\n';
        std::cerr << "Description: " << e.what() << '\n';

        return 2;
    }
    catch (const SyntaxError& e) {

        std::cerr << "\nSYNTAX ERROR\n";
        std::cerr << "Line: " << e.getLine()
                  << ", Column: " << e.getColumn() << '\n';
        std::cerr << "Description: " << e.what() << '\n';

        return 3;
    }
    catch (const RuntimeError& e) {

        std::cerr << "\nRUNTIME ERROR\n";
        std::cerr << "Line: " << e.getLine()
                  << ", Column: " << e.getColumn() << '\n';
        std::cerr << "Description: " << e.what() << '\n';

        return 4;
    }
    catch (const std::exception& e) {

        std::cerr << "\nERROR: " << e.what() << '\n';
        return 1;
    }
}
