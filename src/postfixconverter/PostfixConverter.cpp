#include "PostfixConverter.h"

TokenList PostfixConverter::Convert(const TokenList& tokens) const
{
    TokenList withConcat = InsertConcatenation(tokens);
    return ToPostfix(withConcat);
}

TokenList PostfixConverter::ToPostfix(const TokenList& tokens) const
{
    TokenList output;
    std::stack<Token> operators;
    for (const Token& token : tokens) {
        DispatchToken(token, output, operators);
    }
    FlushRemainingOperators(output, operators);
    return output;
}

void PostfixConverter::DispatchToken(const Token& token, TokenList& output, std::stack<Token>& operators) const
{
    switch (token.type) {
        case TokenType::Literal:
            HandleLiteral(token, output);
            break;
        case TokenType::LParen:
            HandleLParen(token, operators);
            break;
        case TokenType::RParen:
            HandleRParen(output, operators);
            break;
        case TokenType::Star:
        case TokenType::Plus:
        case TokenType::Concat:
            HandleOperator(token, output, operators);
            break;
        default:
            throw std::runtime_error("Invalid token type");
    }
}

void PostfixConverter::HandleLiteral(const Token& token, TokenList& output) const
{
    output.push_back(token);
}

void PostfixConverter::HandleLParen(const Token& token, std::stack<Token>& operators) const
{
    operators.push(token);
}

void PostfixConverter::HandleRParen(TokenList& output, std::stack<Token>& operators) const
{
    PopUntilLParen(output, operators);
    DiscardLParen(operators);
}

void PostfixConverter::HandleOperator(const Token& token, TokenList& output, std::stack<Token>& operators) const
{
    PopWhileHigherOrEqualPrecedence(token.type, output, operators);
    operators.push(token);
}

void PostfixConverter::PopUntilLParen(TokenList& output, std::stack<Token>& operators) const
{
    while (!operators.empty() && operators.top().type != TokenType::LParen) {
        output.push_back(operators.top());
        operators.pop();
    }
}

void PostfixConverter::DiscardLParen(std::stack<Token>& operators) const
{
    if (!operators.empty()) {
        operators.pop();
    }
}

void PostfixConverter::PopWhileHigherOrEqualPrecedence(TokenType current, TokenList& output, std::stack<Token>& operators) const
{
    while (!operators.empty()
           && operators.top().type != TokenType::LParen
           && Precedence(operators.top().type) >= Precedence(current)) {
        output.push_back(operators.top());
        operators.pop();
    }
}

void PostfixConverter::FlushRemainingOperators(TokenList& output, std::stack<Token>& operators) const
{
    while (!operators.empty()) {
        output.push_back(operators.top());
        operators.pop();
    }
}