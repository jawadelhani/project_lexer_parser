/**
 * @file Token.cpp
 * @brief Implementation of the TokenType class that defines the different types of tokens.
 *
 * @author Jawad
 * @date 2026-05
 */
#pragma once

class TokenType {
public:
    enum Type {
        Identifier,
        Number,
        String,

        Lparen,
        Rparen,

        Lbrace,
        Rbrace,

        Colon,
        Semicolon,
        Comma,

        EndOfFile
    };
};