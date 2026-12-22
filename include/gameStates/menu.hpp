#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

#include "../gamectx.hpp"
#include "play.hpp"

class MenuState : public GameState {
private:
    std::unique_ptr<sf::Sprite> startButton;

public:
    explicit MenuState(GameContext& ctx);

    void onEnter() override;
    void onExit() override;
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render() override;
};
