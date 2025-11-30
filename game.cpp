#include "game.hpp"
#include "Level1.hpp"
#include <vector>
#include "pacman.hpp"
#include "pink.hpp"
#include "red.hpp"
#include "purple.hpp"
#include "orange.hpp"
#include "blue.hpp"
#include "dot.hpp"
#include "music.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "Level2.hpp"
#include "Level3.hpp"
bool Game::init()
{
	//Initialization flag
	bool success = true;

	//Create window
	gWindow = new sf::RenderWindow(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "PacMan Pursuit");
	if( gWindow == nullptr )
	{
		printf( "Window could not be created!\n" );
		success = false;
	}

	return success;
}

bool Game::loadMedia()
{
	//Loading success flag
	bool success = true;
	
    gTexture = loadTexture("./assets/welcome.jpg");
	if(gTexture == nullptr)
    {
        printf("Unable to load welcome image!\n");
        success = false;
    }
	else
	{
		gSprite.setTexture(*gTexture);
	}
	return success;
}


void Game::close()
{
	//Free loaded images
	if(assets != nullptr)
	{
		delete assets;
		assets = nullptr;
	}
	if(gTexture != nullptr)
	{
		delete gTexture;
		gTexture = nullptr;
	}
	
	//Destroy window
	if(gWindow != nullptr)
	{
		delete gWindow;
		gWindow = nullptr;
	}
}

sf::Texture* Game::loadTexture( std::string path )
{
	//The final texture
	sf::Texture* newTexture = new sf::Texture();

	//Load image at specified path
	if( !newTexture->loadFromFile( path ) )
	{
		printf( "Unable to load image %s!\n", path.c_str() );
		delete newTexture;
		return nullptr;
	}

	return newTexture;
}

// void Game::run( )
// {
// 	bool quit = false;
// 	sf::Event e;
// 	bool mainscreen=false; //will be true when the game moves from the start screen to the main screen

// 	//adjusting fps
// 	const int targetFPS = 60;
//     sf::Clock clock;
//     sf::Time timePerFrame = sf::seconds(1.0f / targetFPS);

// 	BackgroundMusic BGM("./music/startup music.wav");
//     BGM.play(-1);

// 	Pacman pacman;
// 	Pink pink;
// 	Purple purple;
// 	Red red;
// 	Dot dot;
// 	Orange orange;
// 	Blue blue;
// 	Level1 level1;
// 	Pacman &pacref = pacman;
// 	Pink &pinkref=pink;
// 	Dot &dotref=dot;
// 	Red &redref=red;
// 	Purple &purpleref=purple;
// 	Blue &blueref=blue;
// 	Orange &orangeref=orange;
// 	Death death ;
// 	Death &deathref= death;

// 	//initializing vector with enemy objects
// 	std::vector<Enemy*> enemies;
//     enemies.push_back(&redref);
//     enemies.push_back(&orangeref);
//     enemies.push_back(&pinkref);
//     enemies.push_back(&purpleref);
//     enemies.push_back(&blueref);

// 	int variable=0;

// 	sf::Sprite backgroundSprite;

// 	while( gWindow->isOpen() && !quit )
// 	{
// 		sf::Time frameStart = clock.getElapsedTime();
// 		//Handle events on queue
// 		while( gWindow->pollEvent( e ) )
// 		{
// 			//User requests quit
// 			if( e.type == sf::Event::Closed )
// 			{
// 				quit = true;
// 				gWindow->close();
// 			}

// 			if(e.type == sf::Event::MouseButtonPressed){
// 				if(assets != nullptr) delete assets;
// 				assets = loadTexture("./assets/elements.png");
// 				if(gTexture != nullptr) delete gTexture;
// 				gTexture = loadTexture("./assets/level1.jpeg");
// 				if(gTexture != nullptr)
// 				{
// 					backgroundSprite.setTexture(*gTexture);
// 				}
// 				mainscreen=true;
// 			}
// 			// Handle keyboard input for moving pacman
//             if (e.type == sf::Event::KeyPressed) 
// 			{
// 				if (variable==0)
// 				{
// 				pacman.movePacman(e.key.code);
// 				}

// 				else
// 				{
// 					pacman.freezepacman(e.key.code);
// 				}
// 			}
			
// 		}

// 		gWindow->clear();
		
// 		// Draw background
// 		if(mainscreen && gTexture != nullptr)
// 		{
// 			gWindow->draw(backgroundSprite);
// 		}
// 		else if(!mainscreen && gTexture != nullptr)
// 		{
// 			gWindow->draw(gSprite);
// 		}

// 		level1.drawObjects(gWindow, assets, enemies, pacref,dotref,deathref,mainscreen);

// 		if (dot.scoregetter() == 9 && dot.checkvalgetter()==1)
// 		{
// 			variable=1;
// 		}
//     	gWindow->display();
		
// 		sf::Time frameTime = clock.getElapsedTime() - frameStart;

//         // Cap the frame rate to achieve the desired fps
//         if (timePerFrame > frameTime) {
//             sf::sleep(timePerFrame - frameTime);
//         }
// 		clock.restart();
// 	}
// }
void Game::run( )
{
    bool quit = false;
    sf::Event e;
    bool mainscreen = false;

    const int targetFPS = 60;
    sf::Clock clock;
    sf::Time timePerFrame = sf::seconds(1.0f / targetFPS);

    BackgroundMusic BGM("./music/startup music.wav");
    BGM.play(-1);

    Pacman pacman;
    Pink pink;
    Purple purple;
    Red red;
    Dot dot;
    Orange orange;
    Blue blue;
    Level1 level1;
    Level2 level2; // Add Level2
    Level3 level3; // Add Level3
    
    Pacman &pacref = pacman;
    Pink &pinkref = pink;
    Dot &dotref = dot;
    Red &redref = red;
    Purple &purpleref = purple;
    Blue &blueref = blue;
    Orange &orangeref = orange;
    Death death;
    Death &deathref = death;

    std::vector<Enemy*> enemies;
    enemies.push_back(&redref);
    enemies.push_back(&orangeref);
    enemies.push_back(&pinkref);
    enemies.push_back(&purpleref);
    enemies.push_back(&blueref);


// Add these after your existing ghost declarations
Pink pink2;
Purple purple2;
Red red2;

// Add references
Pink &pinkref2 = pink2;
Purple &purpleref2 = purple2;
Red &redref2 = red2;

// Add to enemies vector
enemies.push_back(&redref2);
enemies.push_back(&pinkref2);
enemies.push_back(&purpleref2);


    int variable = 0;
    int currentLevel = 1; // Track current level (1 or 2)
    sf::Sprite backgroundSprite;
    bool showDeathLimitMessage = false; // Flag to show death limit exceeded message
    int messageDisplayFrames = 0; // Counter for message display duration
    
    // Helper function to reset Level 1 enemies to starting positions
    auto resetLevel1Enemies = [&]() {
        for (auto enemy : enemies) {
            if (Red* redEnemy = dynamic_cast<Red*>(enemy)) {
                redEnemy->resetLevel1();
            }
            else if (Pink* pinkEnemy = dynamic_cast<Pink*>(enemy)) {
                pinkEnemy->resetLevel1();
            }
            else if (Purple* purpleEnemy = dynamic_cast<Purple*>(enemy)) {
                purpleEnemy->resetLevel1();
            }
            else if (Orange* orangeEnemy = dynamic_cast<Orange*>(enemy)) {
                orangeEnemy->resetLevel1();
            }
            else if (Blue* blueEnemy = dynamic_cast<Blue*>(enemy)) {
                blueEnemy->resetLevel1();
            }
        }
    };

    while( gWindow->isOpen() && !quit )
    {
        sf::Time frameStart = clock.getElapsedTime();
        
        while( gWindow->pollEvent( e ) )
        {
            if( e.type == sf::Event::Closed )
            {
                quit = true;
                gWindow->close();
            }

            if(e.type == sf::Event::MouseButtonPressed && !mainscreen){
                // Start Level 1
                if(assets != nullptr) delete assets;
                assets = loadTexture("./assets/elements.png");
                if(gTexture != nullptr) delete gTexture;
                gTexture = loadTexture("./assets/level1.jpeg");
                if(gTexture != nullptr)
                {
                    backgroundSprite.setTexture(*gTexture);
                }
                mainscreen = true;
                currentLevel = 1;
                variable = 0; // Reset freeze state
                // Reset to Level 1 positions
                dot.initializeLevel1Dots();
                pacref.pacresetter(pacref.pacgetter());
                Pacman::setLevel(1); // Set boundaries for Level 1
                death.reset(); // Reset death counter for new level attempt
            }
            
            if (e.type == sf::Event::KeyPressed) 
            {
                if (variable == 0)
                {
                    pacman.movePacman(e.key.code);
                }
                else
                {
                    pacman.freezepacman(e.key.code);
                }
            }
        }

        gWindow->clear();
        
        // Draw background
        if(mainscreen && gTexture != nullptr)
        {
            gWindow->draw(backgroundSprite);
        }
        else if(!mainscreen && gTexture != nullptr)
        {
            gWindow->draw(gSprite);
        }

        // Handle death limit message display and reset
        if (showDeathLimitMessage)
        {
            messageDisplayFrames--;
            if (messageDisplayFrames <= 0)
            {
                showDeathLimitMessage = false;
                // Reset the current level
                if (currentLevel == 1)
                {
                    dot.initializeLevel1Dots();
                    pacref.pacresetter(pacref.pacgetter());
                    Pacman::setLevel(1);
                    resetLevel1Enemies(); // Reset enemies to Level 1 starting positions
                }
                else if (currentLevel == 2)
                {
                    level2.initializeLevel2(enemies, pacref, dotref);
                }
                else if (currentLevel == 3)
                {
                    level3.initializeLevel3(enemies, pacref, dotref);
                }
                death.reset(); // Reset death counter for retry
                variable = 0; // Unfreeze to allow retry
            }
        }

        // Draw current level
        if (currentLevel == 1) {
            level1.drawObjects(gWindow, assets, enemies, pacref, dotref, deathref, mainscreen);
            
            // Check death limit continuously - reset immediately if exceeded
            // Level 1: 5 deaths max, Level 2: 8 deaths max
            int deathLimit = (currentLevel == 2) ? 8 : 5;
            if (death.valueget() > deathLimit && !showDeathLimitMessage && variable == 0)
            {
                // Death limit exceeded - show message and prepare to reset
                variable = 1; // Freeze to show message
                showDeathLimitMessage = true;
                messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
            }
            
            // Show death limit message if needed
            if (showDeathLimitMessage)
            {
                Game a;
                int deathLimit = (currentLevel == 2) ? 8 : 5;
                std::string message = "Too many deaths! Replay level (Max: " + std::to_string(deathLimit) + ")";
                a.renderText(gWindow, message, 400, 300);
            }
            
            // Check if Level 1 is complete, then check death limit before switching to Level 2
            if (dot.scoregetter() == 9 && dot.checkvalgetter() == 1 && variable == 0)
            {
                // Check death limit: must have 5 or fewer deaths to advance
                if (death.valueget() <= 5)
                {
                    variable = 1; // Freeze Level 1
                    // Switch to Level 2
                    currentLevel = 2;
                    if(gTexture != nullptr) delete gTexture;
                    gTexture = loadTexture("./assets/level2.png");
                    if(gTexture != nullptr) {
                        backgroundSprite.setTexture(*gTexture);
                    }
                    // Initialize Level 2 positions
                    level2.initializeLevel2(enemies, pacref, dotref);
                    Pacman::setLevel(2); // Set boundaries for Level 2
                    death.reset(); // Reset death counter for Level 2
                    variable = 0; // Allow movement in Level 2
                }
                else
                {
                    // Death limit exceeded - show message and prepare to reset
                    variable = 1; // Freeze to show message
                    showDeathLimitMessage = true;
                    messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
                }
            }
        } else if (currentLevel == 2) {
            level2.drawObjects(gWindow, assets, enemies, pacref, dotref, deathref, mainscreen);
            
            // Check death limit continuously - reset immediately if exceeded
            // Level 2: 8 deaths max
            if (death.valueget() > 8 && !showDeathLimitMessage && variable == 0)
            {
                // Death limit exceeded - show message and prepare to reset
                variable = 1; // Freeze to show message
                showDeathLimitMessage = true;
                messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
            }
            
            // Show death limit message if needed
            if (showDeathLimitMessage)
            {
                Game a;
                a.renderText(gWindow, "Too many deaths! Replay level (Max: 8)", 400, 300);
            }
            
            // Check if Level 2 is complete, then check death limit before switching to Level 3
            if (dot.scoregetter() == 15 && dot.checkvalgetter() == 1 && variable == 0)
            {
                // Check death limit: must have 8 or fewer deaths to advance
                if (death.valueget() <= 8)
                {
                    variable = 1; // Freeze Level 2
                    // Switch to Level 3
                    currentLevel = 3;
                    if(gTexture != nullptr) delete gTexture;
                    gTexture = loadTexture("./assets/level3.png");
                    if(gTexture != nullptr) {
                        backgroundSprite.setTexture(*gTexture);
                    }
                    // Initialize Level 3 positions
                    level3.initializeLevel3(enemies, pacref, dotref);
                    Pacman::setLevel(3); // Set boundaries for Level 3
                    death.reset(); // Reset death counter for Level 3
                    variable = 0; // Allow movement in Level 3
                }
                else
                {
                    // Death limit exceeded - show message and prepare to reset
                    variable = 1; // Freeze to show message
                    showDeathLimitMessage = true;
                    messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
                }
            }
        } else if (currentLevel == 3) {
            level3.drawObjects(gWindow, assets, enemies, pacref, dotref, deathref, mainscreen);
            
            // Check death limit continuously - reset immediately if exceeded
            int deathLimit = 8; // Level 3 death limit (can be customized)
            if (death.valueget() > deathLimit && !showDeathLimitMessage && variable == 0)
            {
                variable = 1; // Freeze to show message
                showDeathLimitMessage = true;
                messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
            }

            // Show death limit message if needed
            if (showDeathLimitMessage)
            {
                Game a;
                std::string message = "Too many deaths! Replay level (Max: " + std::to_string(deathLimit) + ")";
                a.renderText(gWindow, message, 400, 300);
            }
            
            // Check if Level 3 is complete
            if (dot.scoregetter() == 15 && dot.checkvalgetter() == 1 && variable == 0)
            {
                // Check death limit for Level 3 completion
                if (death.valueget() <= deathLimit)
                {
                    variable = 1; // Freeze Level 3 - game complete
                }
                else
                {
                    // Death limit exceeded - show message and prepare to reset
                    variable = 1; // Freeze to show message
                    showDeathLimitMessage = true;
                    messageDisplayFrames = 120; // Show message for ~2 seconds at 60 FPS
                }
            }
        }
        
        gWindow->display();
        
        sf::Time frameTime = clock.getElapsedTime() - frameStart;
        if (timePerFrame > frameTime) {
            sf::sleep(timePerFrame - frameTime);
        }
        clock.restart();
    }
}

// Static font member definition
sf::Font Game::font;

void Game::renderText(sf::RenderWindow* window, const std::string& text, int x, int y)
{
    // Try to load font if not already loaded
    static bool fontLoaded = false;
    static bool fontLoadFailed = false;
    
    if (!fontLoaded && !fontLoadFailed)
    {
        // Try multiple font paths - prioritize fonts folder
        const char* fontPaths[] = {
            "./fonts/arialbd.ttf",        // Arial Bold (from local fonts folder)
            "./fonts/arial.ttf",          // Arial Regular (from local fonts folder)
            "./fonts/ARIALNB.TTF",        // Arial Narrow Bold (from local fonts folder)
            "./fonts/ARIALN.TTF",         // Arial Narrow (from local fonts folder)
            "./fonts/ariblk.ttf",         // Arial Black (from local fonts folder)
            "DejaVuSans-Bold.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/calibri.ttf",
            "C:/Windows/Fonts/tahoma.ttf",
            "C:/Windows/Fonts/verdana.ttf",
            "C:/Windows/Fonts/msyh.ttc",  // Microsoft YaHei (common on Windows)
            nullptr
        };
        
        bool loaded = false;
        for (int i = 0; fontPaths[i] != nullptr; i++)
        {
            if (font.loadFromFile(fontPaths[i]))
            {
                loaded = true;
                fontLoaded = true;
                break;
            }
        }
        
        if (!loaded)
        {
            // If all fonts fail, mark as failed and skip text rendering
            fontLoadFailed = true;
            // Don't print error - just silently skip text rendering
            return;
        }
    }
    
    // If font loading failed, skip rendering
    if (fontLoadFailed)
    {
        return;
    }

    // Create text object
    sf::Text textObj;
    textObj.setFont(font);
    textObj.setString(text);
    textObj.setCharacterSize(30);  // Increased size for better visibility
    textObj.setFillColor(sf::Color::Yellow);  // Yellow color for better visibility
    textObj.setOutlineColor(sf::Color::Black);  // Black outline for contrast
    textObj.setOutlineThickness(2);
    textObj.setPosition(x, y);

    // Render the text
    window->draw(textObj);
}
