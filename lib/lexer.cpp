/**
 * @file lexer.h
 * @brief Implementation of the lexer for tokenizing the input file.
 *
 * @author Jawad
 * @date 2026-05
 */
#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& source)
    : src(source), pos(0) {}

char Lexer::current() {
    if (pos >= src.size()) return '\0';
    return src[pos];
}

void Lexer::advance() {
    if (pos < src.size()) pos++;
}

void Lexer::skipWhitespace() {
    while (std::isspace(current())) advance();
}

std::string Lexer::readWord() {
    std::string s;
    while (std::isalnum(current()) || current() == '_') {
        s += current();
        advance();
    }
    return s;
}

std::string Lexer::readNumber() {
    std::string s;
    while (std::isdigit(current()) || current() == '.') {
        s += current();
        advance();
    }
    return s;
}

std::vector<SimpleToken> Lexer::tokenize() {
    std::vector<SimpleToken> out;

    bool expectCellName = false;

    while (current() != '\0') {
        skipWhitespace();

        if (current() == '\0') break;

        // symbols
        if (current() == '(') {
            out.push_back({"("});
            advance();
            expectCellName = true;
            continue;
        }

        if (current() == ')') {
            out.push_back({")"});
            advance();
            continue;
        }

        // words
        if (std::isalpha(current()) || current() == '_') {
            std::string word = readWord();

            if (word == "cell") {
                out.push_back({"cell"});
            }
            else if (word == "area") {
                out.push_back({"area"});

                // move to ':'
                while (current() != ':' && current() != '\0') advance();
                if (current() == ':') advance();

                skipWhitespace();

                std::string num = readNumber();
                if (!num.empty()) {
                    out.push_back({num});
                }
            }
            else {
                // cell name after '('
                if (expectCellName) {
                    out.push_back({word});
                    expectCellName = false;
                }
            }

            continue;
        }

        // ignore everything else
        advance();
    }

    return out;
}