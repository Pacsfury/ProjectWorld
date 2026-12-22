#pragma once
#include <SFML/Graphics.hpp>

#include "../gamectx.hpp"

class PlayState : public GameState {
private:
    sf::CircleShape player{50.f};

public:
    explicit PlayState(GameContext& ctx);

    void onEnter() override;
    void onExit() override;
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render() override;
};