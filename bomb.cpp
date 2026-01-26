// // #include "bomb.hpp"
// // #include <iostream>

// // Bomb::Bomb(const sf::IntRect& src,
// //            const sf::IntRect& mover,
// //            Axis axis,
// //            int level1Min,
// //            int level1Max,
// //            int speed)
// //     : Enemy(src, mover, axis, level1Min, level1Max, speed), isActive(false) {
// //     loadTexture();
// //     // Start off-screen
// //     moverRect.left = -100;
// //     moverRect.top = -100;
// // }

// // void Bomb::loadTexture() {
// //     if (!texture.loadFromFile("assets/bomb.png")) {
// //         std::cout << "Error: Could not load assets/bomb.png texture!" << std::endl;
// //         // Create fallback red square
// //         sf::Image fallbackImage;
// //         fallbackImage.create(32, 32, sf::Color::Red);
// //         texture.loadFromImage(fallbackImage);
// //     }
// //     sprite.setTexture(texture);
    
// //     sf::FloatRect bounds = sprite.getLocalBounds();
// //     sprite.setOrigin(bounds.width / 2, bounds.height / 2);
// //     sprite.setScale(0.3f, 0.3f);
// // }

// // void Bomb::drawEnemy(sf::RenderWindow* window, sf::Texture* assets, int currentLevel) {
// //     if (!isActive) return;
    
// //     // Use bomb sprite
// //     if (window) {
// //         // Update sprite position to match moverRect
// //         sprite.setPosition(moverRect.left + moverRect.width/2, 
// //                           moverRect.top + moverRect.height/2);
// //         window->draw(sprite);
// //     }
    
// //     // Use movement based on level (from base Enemy class)
// //     int level = Pacman::getLevel();
// //     if (level == 1) {
// //         moveLevel1();
// //     } else if (level == 2 || level == 3) {
// //         moveLevel2();
// //     }
// // }

// // void Bomb::resetLevel1() {
// //     // Bomb doesn't appear in Level 1
// //     deactivate();
// //     moverRect.left = -100;
// //     moverRect.top = -100;
// // }

// // void Bomb::resetLevel2() {
// //     // Level 2 bomb - positioned in middle play area
// //     isActive = true;
// //     // Position bomb in Level 2 middle play area
// //     moverRect.left = 600;  // X position
// //     moverRect.top = 300;   // Y position
// //     // Set bomb size
// //     moverRect.width = 32;
// //     moverRect.height = 32;
// // }

// // void Bomb::resetLevel3() {
// //     // Level 3 bomb - positioned in middle play area
// //     isActive = true;
// //     // Position bomb in Level 3 middle play area
// //     moverRect.left = 450;  // X position for first bomb
// //     moverRect.top = 250;   // Y position for first bomb
// //     moverRect.width = 32;
// //     moverRect.height = 32;
// // }

// // void Bomb::activate() {
// //     isActive = true;
// // }

// // void Bomb::deactivate() {
// //     isActive = false;
// //     moverRect.left = -100;
// //     moverRect.top = -100;
// // }
// #include "bomb.hpp"
// #include <iostream>

// Bomb::Bomb(const sf::IntRect& src,
//            const sf::IntRect& mover,
//            Axis axis,
//            int level1Min,
//            int level1Max,
//            int speed)
//     : Enemy(src, mover, axis, level1Min, level1Max, speed), isActive(false) {
//     loadTexture();
//     // Start off-screen
//     moverRect.left = -100;
//     moverRect.top = -100;
// }

// void Bomb::loadTexture() {
//     if (!texture.loadFromFile("assets/bomb.png")) {
//         std::cout << "Error: Could not load assets/bomb.png texture!" << std::endl;
//         // Create fallback red square
//         sf::Image fallbackImage;
//         fallbackImage.create(32, 32, sf::Color::Red);
//         texture.loadFromImage(fallbackImage);
//     }
//     sprite.setTexture(texture);
    
//     sf::FloatRect bounds = sprite.getLocalBounds();
//     sprite.setOrigin(bounds.width / 2, bounds.height / 2);
//     sprite.setScale(0.3f, 0.3f);
// }

// // FIXED: Match EXACT signature from Enemy base class
// void Bomb::drawEnemy(sf::RenderWindow* window, sf::Texture* assets) {
//     if (!isActive) return;
    
//     // Use bomb sprite instead of default enemy rendering
//     if (window && texture.getSize().x > 0) {
//         // Update sprite position to match moverRect
//         sprite.setPosition(moverRect.left + moverRect.width/2, 
//                           moverRect.top + moverRect.height/2);
//         window->draw(sprite);
//     }
    
//     // Call base class movement (which will call moveLevel1/moveLevel2 based on current level)
//     // We need to manually call the movement since we're overriding drawEnemy
//     int level = Pacman::getLevel();
//     if (level == 1) {
//         moveLevel1();
//     } else if (level == 2 || level == 3) {
//         moveLevel2();
//     }
// }

// void Bomb::resetLevel1() {
//     // Bomb doesn't appear in Level 1
//     deactivate();
//     moverRect.left = -100;
//     moverRect.top = -100;
// }

// void Bomb::resetLevel2() {
//     // Level 2 bomb - positioned in middle play area
//     isActive = true;
//     // Position bomb in Level 2 middle play area
//     moverRect.left = 600;  // X position
//     moverRect.top = 300;   // Y position
//     // Set bomb size
//     moverRect.width = 32;
//     moverRect.height = 32;
// }

// void Bomb::resetLevel3() {
//     // Level 3 bomb - positioned in middle play area
//     isActive = true;
//     // Position bomb in Level 3 middle play area
//     moverRect.left = 450;  // X position for first bomb
//     moverRect.top = 250;   // Y position for first bomb
//     moverRect.width = 32;
//     moverRect.height = 32;
// }

// void Bomb::activate() {
//     isActive = true;
// }

// void Bomb::deactivate() {
//     isActive = false;
//     moverRect.left = -100;
//     moverRect.top = -100;
// }
#include "bomb.hpp"
#include <iostream>

Bomb::Bomb(const sf::IntRect& src,
           const sf::IntRect& mover,
           Axis axis,
           int level1Min,
           int level1Max,
           int speed)
    : Enemy(src, mover, axis, level1Min, level1Max, speed), isActive(false) {
    loadTexture();
    // Start off-screen
    moverRect.left = -100;
    moverRect.top = -100;
}

void Bomb::loadTexture() {
    if (!texture.loadFromFile("assets/bomb.png")) {
        std::cout << "Error: Could not load assets/bomb.png texture!" << std::endl;
        // Create fallback red square
        sf::Image fallbackImage;
        fallbackImage.create(32, 32, sf::Color::Red);
        texture.loadFromImage(fallbackImage);
    }
    sprite.setTexture(texture);
    
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2, bounds.height / 2);
    sprite.setScale(0.3f, 0.3f);
}

void Bomb::drawEnemy(sf::RenderWindow* window, sf::Texture* assets) {
    if (!isActive) return;
    
    // Use bomb sprite instead of default enemy rendering
    if (window && texture.getSize().x > 0) {
        // Update sprite position to match moverRect
        sprite.setPosition(moverRect.left + moverRect.width/2, 
                          moverRect.top + moverRect.height/2);
        window->draw(sprite);
    }
    
    // FIX: Get current level - we need to include pacman.hpp
    // But actually, we can just move the bomb based on its own logic
    // Since bombs don't need to know the level for movement
    
    // Simple bomb movement - just bounce like other enemies in Level 2/3
    moveLevel2(); // Bombs move with Level 2 movement pattern
}

void Bomb::resetLevel1() {
    // Bomb doesn't appear in Level 1
    deactivate();
    moverRect.left = -100;
    moverRect.top = -100;
}

void Bomb::resetLevel2() {
    // Level 2 bomb - positioned in middle play area
    isActive = true;
    // Position bomb in Level 2 middle play area
    moverRect.left = 600;  // X position
    moverRect.top = 300;   // Y position
    // Set bomb size
    moverRect.width = 32;
    moverRect.height = 32;
}

void Bomb::resetLevel3() {
    // Level 3 bomb - positioned in middle play area
    isActive = true;
    // Position bomb in Level 3 middle play area
    moverRect.left = 450;  // X position for first bomb
    moverRect.top = 250;   // Y position for first bomb
    moverRect.width = 32;
    moverRect.height = 32;

      std::cout << "Bomb: resetLevel3 called at (" << moverRect.left << ", " << moverRect.top << ")" << std::endl;
}

void Bomb::activate() {
    isActive = true;
}

void Bomb::deactivate() {
    isActive = false;
    moverRect.left = -100;
    moverRect.top = -100;
}