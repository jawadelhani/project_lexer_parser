#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <unordered_map>
#include "token.h"

struct Instance {
    std::string moduleType;
    std::string instanceName;
};

struct Module {
    std::string name;
    std::vector<Instance> instances;
};

class Parser {
private:
    std::vector<Token> tokens;
    size_t pos;

public:
    std::unordered_map<std::string, Module> modules;

    Parser(const std::vector<Token>& t);

    void parse();

    void printModules();

private:
    Token current();

    Token peek(int offset = 1);

    void advance();

    bool match(TokenType type);

    void parseModule();
};

#endif