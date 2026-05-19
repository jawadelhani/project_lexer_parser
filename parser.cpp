#include "parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& t)
    : tokens(t), pos(0) {}

Token Parser::current() {

    if (pos >= tokens.size())
        return tokens.back();

    return tokens[pos];
}

Token Parser::peek(int offset) {

    if (pos + offset >= tokens.size())
        return tokens.back();

    return tokens[pos + offset];
}

void Parser::advance() {

    if (pos < tokens.size())
        pos++;
}

bool Parser::match(TokenType type) {

    if (current().type == type) {

        advance();
        return true;
    }

    return false;
}

void Parser::parse() {

    while (current().type != TokenType::END_OF_FILE) {

        if (current().type == TokenType::MODULE) {
            parseModule();
        }
        else {
            advance();
        }
    }
}

void Parser::parseModule() {

    advance();

    if (current().type != TokenType::IDENTIFIER) {

        std::cerr << "Expected module name\n";
        return;
    }

    Module mod;

    mod.name = current().value;

    advance();

    while (current().type != TokenType::ENDMODULE &&
           current().type != TokenType::END_OF_FILE) {

        if (current().type == TokenType::IDENTIFIER &&
            peek().type == TokenType::IDENTIFIER &&
            peek(2).type == TokenType::LPAREN) {

            Instance inst;

            inst.moduleType = current().value;
            inst.instanceName = peek().value;

            mod.instances.push_back(inst);
        }

        advance();
    }

    modules[mod.name] = mod;

    if (current().type == TokenType::ENDMODULE)
        advance();
}

void Parser::printModules() {

    for (const auto& pair : modules) {

        const Module& mod = pair.second;

        std::cout << "\n=================================\n";

        std::cout
            << "MODULE: "
            << mod.name
            << "\n";

        std::cout << "=================================\n";

        if (mod.instances.empty()) {

            std::cout << "No instances\n";
        }
        else {

            for (const auto& inst : mod.instances) {

                std::cout
                    << "Instance Type : "
                    << inst.moduleType
                    << "\n";

                std::cout
                    << "Instance Name : "
                    << inst.instanceName
                    << "\n\n";
            }
        }
    }
}