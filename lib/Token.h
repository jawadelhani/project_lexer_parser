/**
 * @file Token.cpp
 * @brief Implementation of the Token class.
 *
 * @author Jawad
 * @date 2026-05
 */

#pragma once

#include <string>
#include "TokenType.h"

class Token {
public:
    TokenType::Type type;
    std::string value;

    Token(TokenType::Type type, std::string value)
        : type(type), value(std::move(value)) {}
};
