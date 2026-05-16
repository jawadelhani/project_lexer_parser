#include <vector>
#include <string>
#include "Token.cpp"

std::vector<std::string> splitString(const std::string &libFile);

std::vector<Token> tokenize(std::string &libFile);

bool isNumber(const std::string& s);
