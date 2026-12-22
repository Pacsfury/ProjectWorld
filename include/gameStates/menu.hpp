#pragma once
#include <SFML/Graphics.hpp>

#include "../gamectx.hpp"
#include "play.hpp"

class MenuState : public GameState {
private:
    sf::RectangleShape startButton{{200.f, 80.f}};

public:
    explicit MenuState(GameContext& ctx);

    void onEnter() override;
    void onExit() override;
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render() override;
};
