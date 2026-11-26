#pragma once
#include "../Token.h"
#include <string>
#include <vector>

class Tokenizer
{
public:
    TokenList Tokenize(const std::string& input) const;
};