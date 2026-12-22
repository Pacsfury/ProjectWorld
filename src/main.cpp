#include <SFML/Graphics.hpp>
#include <optional>

#include "../include/gameStates/menu.hpp"
#include "../include/gamectx.hpp"
#include "../include/resources.hpp"
#include "../include/states.hpp"

void fitView(sf::RenderWindow& window) {
    const sf::Vector2u size = window.getSize();
    if (size.x == 0 || size.y == 0)
        return;

    sf::View view(sf::Vector2f{960.f, 540.f}, sf::Vector2f{1920.f, 1080.f});
    const float aspect = static_cast<float>(size.x) / size.y;
    sf::FloatRect viewport{{0.f, 0.f}, {1.f, 1.f}};

    if (aspect > 16.f / 9.f) {
        viewport.size.x = (16.f / 9.f) / aspect;
        viewport.position.x = (1.f - viewport.size.x) / 2.f;
    } else {
        viewport.size.y = aspect / (16.f / 9.f);
        viewport.position.y = (1.f - viewport.size.y) / 2.f;
    }

    view.setViewport(viewport);
    window.setView(view);
}

int main() {
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "ProjectWorld", sf::State::Fullscreen);
    window.setFramerateLimit(20);
    window.setKeyRepeatEnabled(false);
    fitView(window);
    bool isFullscreen = true;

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

        bool toggleFullscreen = false;
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (event->is<sf::Event::Resized>())
                fitView(window);
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::F11) {
                    toggleFullscreen = true;
                }
            }

            activeState->handleInput(*event);
        }

        if (toggleFullscreen && window.isOpen()) {
            isFullscreen = !isFullscreen;
            if (isFullscreen) {
                window.create(sf::VideoMode::getDesktopMode(), "ProjectWorld", sf::State::Fullscreen);
            } else {
                window.create(sf::VideoMode({1280, 720}), "ProjectWorld", sf::State::Windowed);
            }
            window.setFramerateLimit(20);
            window.setKeyRepeatEnabled(false);
            fitView(window);
        }

        float dt = clock.restart().asSeconds();
        activeState->update(dt);

        window.clear(sf::Color::Black);
        activeState->render();
        window.display();
    }

    return 0;
}
