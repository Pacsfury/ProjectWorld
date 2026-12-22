#pragma once
#include <SFML/Window/Event.hpp>
#include <memory>
#include <vector>

struct GameContext;

class GameState {
protected:
    GameContext& context;

public:
    GameState(GameContext& ctx) : context(ctx) {}
    virtual ~GameState() = default;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void handleInput(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render() = 0;
};

class StateMachine {
private:
    std::vector<std::unique_ptr<GameState>> states;
    std::unique_ptr<GameState> newState;
    bool isRemoving = false;
    bool isAdding = false;
    bool isReplacing = false;

public:
    void AddState(std::unique_ptr<GameState> state, bool replacing = true);

    void RemoveState();

    void ProcessStateChanges();

    GameState* GetActiveState();
};
