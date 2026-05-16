#include "lexer.h"


std::vector<std::string> splitString(const std::string &libFile){
    std::vector<std::string> words;
    std::string word;

    for (char c :libFile) {

        if (c != ' ' && c != '\n') {
            word += c;
        } 
        else if (!word.empty()) {
                words.push_back(word);
                word.clear();
            }   
        }

    if (!word.empty()) {
        words.push_back(word);
    }
    return words;
}


std::vector<Token> tokenize(const std::string& libFile) {

    std::vector<Token> tokens;
    std::vector<std::string> words = splitString(libFile);

    for (const auto& word : words) {

        if (word == "(")
            tokens.push_back({TokenType::Lparen, word});

        else if (word == ")")
            tokens.push_back({TokenType::Rparen, word});

        else if (word == "{")
            tokens.push_back({TokenType::Lbrace, word});

        else if (word == "}")
            tokens.push_back({TokenType::Rbrace, word});

        else if (word == ":")
            tokens.push_back({TokenType::colon, word});

        else if (word == ";")
            tokens.push_back({TokenType::semicolon, word});

        else if (word == ",")
            tokens.push_back({TokenType::comma, word});

        else if (isNumber(word))
            tokens.push_back({TokenType::Number, word});

        else
            tokens.push_back({TokenType::Identifier, word});
    }

    return tokens;
}

bool isNumber(const std::string& s) {
    
    bool dotFound = false;

    for (char c : s) {

        if (c == '.') {

            if (dotFound)
                return false;

            dotFound = true;
        }
        else if (!isdigit(c)) {
            return false;
        }
    }

    return  true;
}