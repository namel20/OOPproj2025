#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class LevelManager {
public:
    LevelManager();

    void loadLevel(int levelNumber);
    void draw(sf::RenderWindow &window);

    std::vector<sf::FloatRect> getWalls() const { return walls; }

private:
    sf::Texture levelTexture;
    sf::Sprite levelSprite;
    std::vector<sf::FloatRect> walls;

    void loadLevel1();
    void loadLevel2();
};
