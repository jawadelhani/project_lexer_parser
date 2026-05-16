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

