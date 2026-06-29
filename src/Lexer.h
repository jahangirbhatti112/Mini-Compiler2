#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <cctype>
#include "Token.h"

class Lexer {
private:
    std::string source;
    size_t index;

    bool isEOF() { return index >= source.length(); }
    char peek() { return isEOF() ? '\0' : source[index]; }
    char advance() { return isEOF() ? '\0' : source[index++]; }

public:
    Lexer(std::string src) : source(src), index(0) {}

    Token nextToken() {
        while (!isEOF() && std::isspace(peek())) {
            advance();
        }

        if (isEOF()) return Token{TOKEN_EOF, ""};

        char current = peek();

        if (std::isdigit(current)) {
            std::string numStr = "";
            while (!isEOF() && std::isdigit(peek())) {
                numStr += advance();
            }
            return Token{TOKEN_NUMBER, numStr};
        }

        if (std::isalpha(current)) {
            std::string wordStr = "";
            while (!isEOF() && std::isalnum(peek())) {
                wordStr += advance();
            }
            if (wordStr == "int") return Token{TOKEN_KEYWORD, wordStr};
            if (wordStr == "while") return Token{TOKEN_KEYWORD, wordStr};
            return Token{TOKEN_IDENTIFIER, wordStr};
        }

        if (current == '=' || current == '+' || current == '-' || current == '*' || current == '/') {
            advance();
            return Token{TOKEN_OPERATOR, std::string(1, current)};
        }

        if (current == ';') {
            advance();
            return Token{TOKEN_SEMI, ";"};
        }

        advance();
        return Token{TOKEN_UNKNOWN, std::string(1, current)};
    }
};

#endif