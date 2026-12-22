#include <SFML/Graphics.hpp>
#include <optional>

#include "../include/gameStates/menu.hpp"
#include "../include/gamectx.hpp"
#include "../include/resources.hpp"
#include "../include/states.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "ProjectWorld");
    window.setFramerateLimit(60);

    StateMachine stateMachine;
    ResourceManager resManager;
    GameContext context{window, stateMachine, resManager};

    // Push the initial state
    stateMachine.AddState(std::make_unique<MenuState>(context));

    sf::Clock clock;

    while (window.isOpen()) {
        stateMachine.ProcessStateChanges();

        GameState* activeState = stateMachine.GetActiveState();
        if (!activeState)
            break;  // Exit if stack is empty

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            activeState->handleInput(*event);
        }

        float dt = clock.restart().asSeconds();
        activeState->update(dt);

        window.clear(sf::Color::Black);
        activeState->render();
        window.display();
    }

    return 0;
}
