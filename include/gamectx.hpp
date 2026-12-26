#pragma once
#include <SFML/Graphics.hpp>

#include "states.hpp"
#include "http.hpp"

class ResourceManager;

struct GameContext {
    sf::RenderWindow& window;
    StateMachine& stateMachine;
    ResourceManager& resourceManager;
    HttpClient http{"http://localhost:8080"};
};
