#pragma once
#include <vector>

enum class TokenType {
    Literal,
    Star,
    Plus,
    Or,
    LParen,
    RParen,
    Concat
};

struct Token {
    TokenType type;
    char value;
};

using TokenList = std::vector<Token>;