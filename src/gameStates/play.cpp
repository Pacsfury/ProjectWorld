#include <SFML/Graphics.hpp>
#include "../../include/gamectx.hpp"
#include "../../include/gameStates/play.hpp"

PlayState::PlayState(GameContext& ctx) : GameState(ctx) {
    player.setFillColor(sf::Color::Green);
    player.setPosition({375.f, 275.f});
}

void PlayState::handleInput(const sf::Event& event) {
}

void PlayState::update(float dt) {
}

void PlayState::render() {
    context.window.draw(player);
}