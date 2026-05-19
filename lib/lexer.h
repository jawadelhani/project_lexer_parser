/**
 * @file lexer.h
 * @brief Header file for the lexer that defines the functions for tokenizing the input file.
 *
 * @author Jawad
 * @date 2026-05
 */

#pragma once

#include <vector>
#include <string>

struct SimpleToken {
    std::string value;
};

class Lexer {
public:
    explicit Lexer(const std::string& source);
    std::vector<SimpleToken> tokenize();

private:
    std::string src;
    size_t pos = 0;

    char current();
    void advance();
    void skipWhitespace();

    std::string readWord();
    std::string readNumber();
};