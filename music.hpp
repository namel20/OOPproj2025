#pragma once

#include <SFML/Audio.hpp>
#include <string>

class BackgroundMusic {
private:
    sf::Music music;
    std::string filePath;

public:
    BackgroundMusic(const std::string& path);
    ~BackgroundMusic();
    void play(int loops = -1);
    void stop();
    void pause();
    void resume();
    bool isPlaying();
};
