#include "NfaBuilder.h"

Nfa NfaBuilder::Build(const TokenList& postfix) const
{
    Nfa nfa;
    FragmentList stack;
    for (const Token& token : postfix) {
        switch (token.type) {
            case TokenType::Literal:
                ApplyLiteral(nfa, stack, token);
                break;
            case TokenType::Star:
                ApplyStar(nfa, stack);
                break;
            case TokenType::Plus:
                ApplyPlus(nfa, stack);
                break;
            case TokenType::Or:
                ApplyOr(nfa, stack);
                break;
            case TokenType::Concat:
                ApplyConcat(nfa, stack);
                break;
            default:
                break;
        }
    }
    if (stack.empty()) {
        int id = nfa.CreateState(true);
        nfa.SetStart(id);
        return nfa;
    }
    nfa.SetStart(stack.back().entry);
    nfa.MarkFinal(stack.back().exit);
    return nfa;
}

void NfaBuilder::ApplyLiteral(Nfa& nfa, FragmentList& stack, const Token& token) const
{
    int entry = nfa.CreateState(false);
    int exit = nfa.CreateState(false);
    nfa.AddTransition(entry, exit, token.value);
    stack.push_back({entry, exit});
}

void NfaBuilder::ApplyStar(Nfa& nfa, FragmentList& stack) const
{
    NfaFragment fragment = stack.back();
    stack.pop_back();
    int entry = nfa.CreateState(false);
    int exit = nfa.CreateState(false);
    nfa.AddTransition(entry, fragment.entry, 'e');
    nfa.AddTransition(fragment.exit, fragment.entry, 'e');
    nfa.AddTransition(fragment.exit, exit, 'e');
    nfa.AddTransition(entry, exit, 'e');
    stack.push_back({entry, exit});
}

void NfaBuilder::ApplyPlus(Nfa& nfa, FragmentList& stack) const
{
    NfaFragment fragment = stack.back();
    stack.pop_back();
    int exit = nfa.CreateState(false);
    nfa.AddTransition(fragment.exit, fragment.entry, 'e');
    nfa.AddTransition(fragment.exit, exit, 'e');
    stack.push_back({fragment.entry, exit});
}

void NfaBuilder::ApplyOr(Nfa& nfa, FragmentList& stack) const
{
    NfaFragment right = stack.back();
    stack.pop_back();
    NfaFragment left = stack.back();
    stack.pop_back();
    int entry = nfa.CreateState(false);
    int exit = nfa.CreateState(false);
    nfa.AddTransition(entry, left.entry, 'e');
    nfa.AddTransition(entry, right.entry, 'e');
    nfa.AddTransition(left.exit, exit, 'e');
    nfa.AddTransition(right.exit, exit, 'e');
    stack.push_back({entry, exit});
}

void NfaBuilder::ApplyConcat(Nfa& nfa, FragmentList& stack) const
{
    NfaFragment right = stack.back();
    stack.pop_back();
    NfaFragment left = stack.back();
    stack.pop_back();
    nfa.AddTransition(left.exit, right.entry, 'e');
    stack.push_back({left.entry, right.exit});
}