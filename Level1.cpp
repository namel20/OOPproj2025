#include <iostream>
#include "Level1.hpp"
#include <vector>
#include <SFML/Graphics.hpp>
using namespace std;

void Level1::drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot,Death& death,bool mainscreen)
{
    // Screen dimensions for positioning
    const int SCREEN_HEIGHT = 657;
    const int SCREEN_WIDTH = 1179;

    //drawing arrow keys to screen
    if(assets != nullptr)
    {
        sf::Sprite arrowSprite;
        arrowSprite.setTexture(*assets);
        arrowSprite.setTextureRect(arrow.srcRect);
        arrowSprite.setPosition(arrow.moverRect.left, arrow.moverRect.top);
        window->draw(arrowSprite);
    }

    // this function is drawing one pacman only right now
    pac.drawPacman(window, assets);  

    //iterating over enemies to draw all of them
    for (auto enemy : enemies) {
        enemy->drawEnemy(window, assets);

        if (Red* redEnemy = dynamic_cast<Red*>(enemy)) {
            // Access the Red object and check collision
            if (pac.pacgetter().checkCollision(redEnemy->redgetter())) {
                pac.pacresetter(pac.pacgetter());
                cout<<"Red collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Blue* BlueEnemy = dynamic_cast<Blue*>(enemy)) {
            // Access the Blue object and check collision
            if (pac.pacgetter().checkCollision(BlueEnemy->Bluegetter())) {
                pac.pacresetter(pac.pacgetter());
                cout<<"Blue collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Orange* OrangeEnemy = dynamic_cast<Orange*>(enemy)) {
            // Access the Orange object and check collision
            if (pac.pacgetter().checkCollision(OrangeEnemy->Orangegetter())) {
                pac.pacresetter(pac.pacgetter());
                cout<<"Orange collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Pink* PinkEnemy = dynamic_cast<Pink*>(enemy)) {
            // Access the Pink object and check collision
            if (pac.pacgetter().checkCollision(PinkEnemy->pinkgetter())) {
                pac.pacresetter(pac.pacgetter());
                cout<<"Pink collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Purple* PurpleEnemy = dynamic_cast<Purple*>(enemy)) {
            // Access the Purple object and check collision
            if (pac.pacgetter().checkCollision(PurpleEnemy->purplegetter())) {
                pac.pacresetter(pac.pacgetter());
                cout<<"Purple collision"<<endl;
                ++death;
                death.display();
            }
        }
    }
    dot.drawDot(window, assets, pac);

    Game a;
    if (mainscreen == true)
    {
        // Display score and death at the bottom of the screen
        string scoreText = "SCORE: " + to_string(dot.scoregetter()) + "/9";
        string deathText = "DEATHS: " + to_string(death.valueget());
        
        // Position at bottom left - using larger font size and better positioning
        a.renderText(window, scoreText, 20, SCREEN_HEIGHT - 80);  // Higher up from bottom
        a.renderText(window, deathText, 20, SCREEN_HEIGHT - 40);  // Closer to bottom
    }
}