#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "../include/resources.hpp"

sf::Texture& ResourceManager::getTexture(const std::string& path) {
    auto it = this->textureMap.find(path);
    if (it == this->textureMap.end()) {
        sf::Texture texture;
        if (!texture.loadFromFile(path)) {
            throw std::runtime_error("Failed to load texture: " + path);
        }
        it = this->textureMap.emplace(path, std::move(texture)).first;
    }
    return it->second;
}
