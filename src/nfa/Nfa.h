#pragma once
#include <vector>

struct NfaState {
    int id;
    bool isFinal;
};

struct NfaTransition {
    int from;
    int to;
    char symbol;
};

using StateList = std::vector<NfaState>;
using TransitionList = std::vector<NfaTransition>;

class Nfa
{
public:
    int CreateState(bool isFinal);
    void MarkFinal(int id);
    void AddTransition(int from, int to, char symbol);
    void SetStart(int id);
    int GetStart() const;
    const StateList& GetStates() const;
    const TransitionList& GetTransitions() const;

private:
    StateList m_states{};
    TransitionList m_transitions{};
    int m_startId = -1;
};