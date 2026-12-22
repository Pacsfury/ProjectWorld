#include <SFML/Graphics.hpp>

#include "../../include/gameStates/menu.hpp"
#include "../../include/gameStates/play.hpp"
#include "../../include/gamectx.hpp"

MenuState::MenuState(GameContext& ctx) : GameState(ctx) {
    startButton.setFillColor(sf::Color::Blue);
    startButton.setPosition({300.f, 260.f});
}

void MenuState::onEnter() {}

void MenuState::onExit() {}

void MenuState::handleInput(const sf::Event& event) {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Enter) {
            context.stateMachine.AddState(std::make_unique<PlayState>(context), true);
        }
    }
}

void MenuState::update(float dt) {}

void MenuState::render() { context.window.draw(startButton); }
