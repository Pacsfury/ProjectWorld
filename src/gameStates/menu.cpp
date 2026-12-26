#include <SFML/Graphics.hpp>

#include "../../include/gameStates/menu.hpp"
#include "../../include/gameStates/play.hpp"
#include "../../include/gamectx.hpp"
#include "../../include/resources.hpp"
#include "../../include/http.hpp"

MenuState::MenuState(GameContext& ctx) : GameState(ctx) {}

void MenuState::onEnter() {
    startButton = std::make_unique<sf::Sprite>(
        context.resourceManager.getTexture("assets/img/play.png"));
    startButton->setScale({0.7, 0.7});
    startButton->setPosition({900.f, 550.f});
}

void MenuState::onExit() {
    startButton.reset();
}

void MenuState::handleInput(const sf::Event& event) {
    if (const auto* mouseClick = event.getIf<sf::Event::MouseButtonPressed>()) { 
        sf::Vector2f mousePos = context.window.mapPixelToCoords(mouseClick->position);

        if ((*startButton).getGlobalBounds().contains(mousePos)) {
            context.stateMachine.AddState(std::make_unique<PlayState>(context), true);
            context.http.post("/matchmaking", R"({"name":"temp", "elo":"temp"})");
        }
    }
}

void MenuState::update(float dt) {}

void MenuState::render() {
    this->context.window.clear(sf::Color::White);
    if (startButton) {
        context.window.draw(*startButton);
    }
}
