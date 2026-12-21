#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class ResourceManager {
public:
    sf::Texture& getTexture(const std::string& path = "");

private:
    std::unordered_map<std::string, sf::Texture> textureMap;
};