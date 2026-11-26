#pragma once
#include "../nfa/Nfa.h"
#include <ostream>
#include <string>

class NfaPrinter
{
public:
    void Print(const Nfa& nfa, std::ostream& out) const;

private:
    std::string StateReference(const Nfa& nfa, int id) const;
    std::string StateBaseName(const Nfa& nfa, int id) const;
};