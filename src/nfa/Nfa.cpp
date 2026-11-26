#include "Nfa.h"

int Nfa::CreateState(bool isFinal) {
    int id = static_cast<int>(m_states.size());
    m_states.push_back({id, isFinal});
    return id;
}

void Nfa::MarkFinal(int id) {
    if (id >= 0 && id < static_cast<int>(m_states.size())) {
        m_states[id].isFinal = true;
    }
}

void Nfa::AddTransition(int from, int to, char symbol) {
    m_transitions.push_back({from, to, symbol});
}

void Nfa::SetStart(int id) {
    m_startId = id;
}

int Nfa::GetStart() const {
    return m_startId;
}

const StateList& Nfa::GetStates() const {
    return m_states;
}

const TransitionList& Nfa::GetTransitions() const {
    return m_transitions;
}