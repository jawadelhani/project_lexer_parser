#include "lexer.h"
#include <iostream>
#include "FileReader.h"

int main() {
    std::string source = FileReader::read("File.lib");

    Lexer lexer(source);

    std::vector<SimpleToken> tokens = lexer.tokenize();

    for (const auto& token : tokens) {
        std::cout << token.value << std::endl;
    }

    return 0;
}