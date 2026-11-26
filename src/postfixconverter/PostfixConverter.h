#pragma once
#include "../Token.h"
#include <stack>
#include <vector>

using TokenList = std::vector<Token>;

class PostfixConverter {
public:
    TokenList Convert(const TokenList& tokens) const;

private:
    TokenList InsertConcatenation(const TokenList& tokens) const;
    TokenList ToPostfix(const TokenList& tokens) const;

    bool NeedsConcat(const Token& left, const Token& right) const;
    int Precedence(TokenType type) const;

    void DispatchToken(const Token& token, TokenList& output, std::stack<Token>& operators) const;
    void HandleLiteral(const Token& token, TokenList& output) const;
    void HandleLParen(const Token& token, std::stack<Token>& operators) const;
    void HandleRParen(TokenList& output, std::stack<Token>& operators) const;
    void HandleOperator(const Token& token, TokenList& output, std::stack<Token>& operators) const;

    void PopUntilLParen(TokenList& output, std::stack<Token>& operators) const;
    void DiscardLParen(std::stack<Token>& operators) const;
    void PopWhileHigherOrEqualPrecedence(TokenType current, TokenList& output, std::stack<Token>& operators) const;
    void FlushRemainingOperators(TokenList& output, std::stack<Token>& operators) const;
};