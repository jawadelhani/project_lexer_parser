#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& text)
    : source(text), pos(0), line(1) {}

char Lexer::peek() {

    if (pos >= source.size())
        return '\0';

    return source[pos];
}

char Lexer::advance() {

    if (pos >= source.size())
        return '\0';

    return source[pos++];
}

void Lexer::skipWhitespace() {

    while (true) {

        char c = peek();

        if (c == ' ' || c == '\t' || c == '\r') {
            advance();
        }
        else if (c == '\n') {
            line++;
            advance();
        }
        else if (c == '/' &&
                 pos + 1 < source.size() &&
                 source[pos + 1] == '/') {

            while (peek() != '\n' &&
                   peek() != '\0') {

                advance();
            }
        }
        else {
            break;
        }
    }
}

Token Lexer::identifier() {

    std::string value;

    while (isalnum(peek()) || peek() == '_') {
        value += advance();
    }

    if (value == "module")
        return {TokenType::MODULE, value, line};

    if (value == "endmodule")
        return {TokenType::ENDMODULE, value, line};

    if (value == "input")
        return {TokenType::INPUT, value, line};

    if (value == "output")
        return {TokenType::OUTPUT, value, line};

    if (value == "inout")
        return {TokenType::INOUT, value, line};

    if (value == "wire")
        return {TokenType::WIRE, value, line};

    if (value == "reg")
        return {TokenType::REG, value, line};

    if (value == "assign")
        return {TokenType::ASSIGN, value, line};

    return {TokenType::IDENTIFIER, value, line};
}

Token Lexer::number() {

    std::string value;

    while (isdigit(peek())) {
        value += advance();
    }

    return {TokenType::NUMBER, value, line};
}

Token Lexer::nextToken() {

    skipWhitespace();

    char c = peek();

    if (c == '\0')
        return {TokenType::END_OF_FILE, "", line};

    if (isalpha(c) || c == '_')
        return identifier();

    if (isdigit(c))
        return number();

    advance();

    switch(c) {

        case '(':
            return {TokenType::LPAREN, "(", line};

        case ')':
            return {TokenType::RPAREN, ")", line};

        case '[':
            return {TokenType::LBRACKET, "[", line};

        case ']':
            return {TokenType::RBRACKET, "]", line};

        case ',':
            return {TokenType::COMMA, ",", line};

        case ';':
            return {TokenType::SEMICOLON, ";", line};

        case '.':
            return {TokenType::DOT, ".", line};

        case ':':
            return {TokenType::COLON, ":", line};

        default:
            return {
                TokenType::UNKNOWN,
                std::string(1, c),
                line
            };
    }
}

std::vector<Token> Lexer::tokenize() {

    std::vector<Token> tokens;

    while (true) {

        Token token = nextToken();

        tokens.push_back(token);

        if (token.type == TokenType::END_OF_FILE)
            break;
    }

    return tokens;
}
