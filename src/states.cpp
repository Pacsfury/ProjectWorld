#include <memory>
#include "../include/states.hpp"

void StateMachine::AddState(std::unique_ptr<GameState> state, bool replacing) {
    isAdding = true;
    isReplacing = replacing;
    newState = std::move(state);
}

void StateMachine::RemoveState() {
    isRemoving = true;
}

// We need to call this ONCE at the start of every frame
void StateMachine::ProcessStateChanges() {
    if (isRemoving && !states.empty()) {
        states.back()->onExit();
        states.pop_back();
        isRemoving = false;
    }

    if (isAdding) {
        if (!states.empty() && isReplacing) {
            states.back()->onExit();
            states.pop_back();
        }
        states.push_back(std::move(newState));
        states.back()->onEnter();
        isAdding = false;
    }
}

GameState* StateMachine::GetActiveState() {
    return states.empty() ? nullptr : states.back().get();
}