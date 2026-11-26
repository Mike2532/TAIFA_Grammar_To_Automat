#include "Tokenizer.h"

TokenList Tokenizer::Tokenize(const std::string& input) const
{
    TokenList tokens;
    for (char character : input) {
        if (character == '*') {
            tokens.push_back({TokenType::Star, character});
        } else if (character == '+') {
            tokens.push_back({TokenType::Plus, character});
        } else if (character == '|') {
            tokens.push_back({TokenType::Or, character});
        } else if (character == '(') {
            tokens.push_back({TokenType::LParen, character});
        } else if (character == ')') {
            tokens.push_back({TokenType::RParen, character});
        } else if (std::isalnum(static_cast<unsigned char>(character))) {
            tokens.push_back({TokenType::Literal, character});
        }
    }
    return tokens;
}