#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <stdio.h>
#include <iostream>
#include <string>
#include <stdlib.h>
#include <time.h>

class Game{
    //Screen dimension constants
    const int SCREEN_WIDTH = 1179; 
    const int SCREEN_HEIGHT = 657; 


    //The window we'll be rendering to
    sf::RenderWindow* gWindow = nullptr;

    //Current displayed texture/sprite
    sf::Texture* gTexture = nullptr;
    sf::Sprite gSprite;

    //global reference to png image sheets
    sf::Texture* assets = nullptr;

    // Font for text rendering (static so it's shared across all instances)
    static sf::Font font;
    

public:

    bool init();
    bool loadMedia();
    void close();
    sf::Texture* loadTexture( std::string path );
    void run();
    void renderText(sf::RenderWindow* window, const std::string& text, int x, int y);
    sf::RenderWindow* getWindow() { return gWindow; }
    
};

