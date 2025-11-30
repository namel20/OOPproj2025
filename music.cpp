#include "music.hpp"
#include <iostream>

BackgroundMusic::BackgroundMusic(const std::string& path) : filePath(path)
{
    if (!music.openFromFile(path))
    {
        std::cerr << "Error: Could not load music file: " << path << std::endl;
    }
}

BackgroundMusic::~BackgroundMusic()
{
    stop();
}

void BackgroundMusic::play(int loops)
{
    if (loops == -1)
    {
        music.setLoop(true);
    }
    else
    {
        music.setLoop(false);
    }
    music.play();
}

void BackgroundMusic::stop()
{
    music.stop();
}

void BackgroundMusic::pause()
{
    music.pause();
}

void BackgroundMusic::resume()
{
    music.play();
}

bool BackgroundMusic::isPlaying()
{
    return music.getStatus() == sf::Music::Playing;
}
