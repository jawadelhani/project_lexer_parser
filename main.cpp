#include "lexer.h"
#include <iostream>
#include <map>
#include "lib/FileReader.h"
#include "parser.h"

int main() {
    std::string source = FileReader::read("gate1.v");

    Lexer lexer(source);

    std::vector<Token> tokens = lexer.tokenize();

    // Count token frequency
    std::map<std::string, int> tokenCount;
    for (const auto& token : tokens) {
        tokenCount[token.value]++;
    }

    Parser parser(tokens);

    parser.parse();

    std::cout
        << "\n\n=========== MODULES ===========\n";

    parser.printModules();

    std::cout << "\n\n=========== TOKEN FREQUENCY ===========\n";
    for (const auto& [token, count] : tokenCount) {
        std::cout << "\"" << token << "\": " << count << std::endl;
    }
    
    
    return 0;
};