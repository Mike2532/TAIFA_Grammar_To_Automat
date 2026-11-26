#include "NfaPrinter.h"

std::string NfaPrinter::StateBaseName(const Nfa& nfa, int id) const
{
    const NfaState& state = nfa.GetStates()[id];
    std::string result = "q" + std::to_string(state.id);
    if (state.isFinal) {
        result += "qF";
    }
    return result;
}

std::string NfaPrinter::StateReference(const Nfa& nfa, int id) const
{
    if (id < 0 || id >= static_cast<int>(nfa.GetStates().size())) {
        return "q" + std::to_string(id);
    }
    const NfaState& state = nfa.GetStates()[id];
    std::string result;
    if (state.isFinal) {
        result += "*";
    }
    result += StateBaseName(nfa, id);
    return result;
}

void NfaPrinter::Print(const Nfa& nfa, std::ostream& out) const
{
    out << "type: moore\n";
    out << "start state: " << StateReference(nfa, nfa.GetStart()) << "\n";
    out << "final states:";
    for (const NfaState& state : nfa.GetStates()) {
        if (state.isFinal) {
            out << " " << StateReference(nfa, state.id);
        }
    }
    out << "\n\n";

    out << "states:\n";
    for (const NfaState& state : nfa.GetStates()) {
        out << StateReference(nfa, state.id) << " | "
            << StateBaseName(nfa, state.id) << " / Y0\n";
    }
    out << "\n";

    out << "transitions:\n";
    for (const NfaTransition& transition : nfa.GetTransitions()) {
        out << StateReference(nfa, transition.from) << " "
            << StateReference(nfa, transition.to) << " "
            << transition.symbol << "\n";
    }
}