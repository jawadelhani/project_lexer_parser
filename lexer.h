#ifndef LEXER_H
#define LEXER_H

#include <vector>
#include <string>
#include "token.h"

class Lexer {
private:
    std::string source;
    size_t pos;
    int line;

public:
    Lexer(const std::string& text);

    std::vector<Token> tokenize();

private:
    char peek();
    char advance();

    void skipWhitespace();

    Token identifier();
    Token number();

    Token nextToken();
};

#endif