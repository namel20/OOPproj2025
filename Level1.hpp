// // #pragma once

// // #include<SFML/Graphics.hpp>
// // #include <vector>
// // #include "pacman.hpp"
// // #include "pink.hpp"
// // #include "red.hpp"
// // #include "purple.hpp"
// // #include "orange.hpp"
// // #include "blue.hpp"
// // #include "death.hpp"
// // #include "dot.hpp"
// // #include "game.hpp"

// // class Level1
// // {
// //     private:
// //         Unit arrow= {{281,401,324,236}, {1000, 100, 120, 120}};
// //         Death deathCounter;
// //     public:
// //         void drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot, Death& death, bool mainscreen);
// // };

// #pragma once

// #include<SFML/Graphics.hpp>
// #include <vector>
// #include "pacman.hpp"
// #include "pink.hpp"
// #include "red.hpp"
// #include "purple.hpp"
// #include "orange.hpp"
// #include "blue.hpp"
// #include "death.hpp"
// #include "dot.hpp"
// #include "game.hpp"

// class Level1
// {
//     private:
//         Unit arrow= {{281,401,324,236}, {1000, 100, 120, 120}};
//         Death deathCounter;
//         const int SCREEN_HEIGHT = 657; // Added for text positioning
//         const int SCREEN_WIDTH = 1179;  // Added for consistency
//     public:
//         void drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot, Death& death, bool mainscreen);
// };
#pragma once

#include<SFML/Graphics.hpp>
#include <vector>
#include "pacman.hpp"
#include "pink.hpp"
#include "red.hpp"
#include "purple.hpp"
#include "orange.hpp"
#include "blue.hpp"
#include "death.hpp"
#include "dot.hpp"
#include "game.hpp"

class Level1
{
    private:
        Unit arrow= {{281,401,324,236}, {1000, 100, 120, 120}};
        Death deathCounter;
    public:
        void drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot, Death& death, bool mainscreen);
};