#pragma once
#include <SFML/Graphics.hpp>

#include "states.hpp"

class ResourceManager;

struct GameContext {
    sf::RenderWindow& window;
    StateMachine& stateMachine;
    ResourceManager& resourceManager;
};