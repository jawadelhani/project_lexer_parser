#include "TokenType.cpp"
#include <string>

class Token{
public:
    TokenType::Type type;
    std::string value;

    Token(TokenType::Type type, std::string value) : type(type), value(value) {}
};

