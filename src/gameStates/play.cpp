#include <SFML/Graphics.hpp>

#include "../../include/gameStates/play.hpp"
#include "../../include/gamectx.hpp"

PlayState::PlayState(GameContext& ctx) : GameState(ctx) {}

void PlayState::onEnter() {
    player.setFillColor(sf::Color::Green);
    player.setPosition({375.f, 275.f});
}

void PlayState::onExit() {}

void PlayState::handleInput(const sf::Event& event) {}

void PlayState::update(float dt) {
    player.move({5.f * dt, 5.f * dt});
}

void PlayState::render() { context.window.draw(player); }
