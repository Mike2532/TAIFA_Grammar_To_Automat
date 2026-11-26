#pragma once
#include "../nfa/Nfa.h"
#include "../Token.h"
#include <vector>

struct NfaFragment
{
    int entry;
    int exit;
};

using FragmentList = std::vector<NfaFragment>;

class NfaBuilder
{
public:
    Nfa Build(const TokenList& postfix) const;

private:
    void ApplyLiteral(Nfa& nfa, FragmentList& stack, const Token& token) const;
    void ApplyStar(Nfa& nfa, FragmentList& stack) const;
    void ApplyPlus(Nfa& nfa, FragmentList& stack) const;
    void ApplyOr(Nfa& nfa, FragmentList& stack) const;
    void ApplyConcat(Nfa& nfa, FragmentList& stack) const;
};