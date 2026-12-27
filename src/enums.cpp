/**
 *
 * enums.cpp
 *
 * This file contains the overloaded operators
 * for the enums used in the lexer and parser.
 *
 */

#include "enums.h"

#include <array>
#include <string_view>

using namespace std::literals;

std::ostream &operator<<(std::ostream &os, CharClass char_class) {
    static constexpr std::array char_class_names = {
        "LETTER"sv,
        "DIGIT"sv,
        "UNKNOWN"sv,
        "END"sv,
    };

    return os << char_class_names[static_cast<int>(char_class)];
}

std::ostream &operator<<(std::ostream &os, const Token &token) {
    static constexpr std::array token_names = {
        "CONST"sv,
        "IDENT"sv,
        "ASSIGN_OP"sv,
        "SEMICOLON"sv,
        "ADD_OP"sv,
        "SUB_OP"sv,
        "MULT_OP"sv,
        "DIV_OP"sv,
        "LEFT_PAREN"sv,
        "RIGHT_PAREN"sv,
        "UNKNOWN"sv,
        "END"sv,
    };

    return os << token_names[static_cast<int>(token)];
}
