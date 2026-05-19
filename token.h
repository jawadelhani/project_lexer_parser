#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    MODULE,
    ENDMODULE,

    INPUT,
    OUTPUT,
    INOUT,
    WIRE,
    REG,
    ASSIGN,

    IDENTIFIER,
    NUMBER,

    LPAREN,
    RPAREN,

    LBRACKET,
    RBRACKET,

    COMMA,
    SEMICOLON,
    DOT,
    COLON,

    END_OF_FILE,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
};

std::string tokenTypeToString(TokenType type);

#endif