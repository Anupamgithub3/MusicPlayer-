#pragma once
#include <string>

class Song {
public:
    std::string title;
    std::string artist;
    std::string album;
    int duration;       // in seconds
    int playCount;

    Song(std::string title, std::string artist, std::string album, int duration);

    std::string getFormattedDuration() const;
    void display() const;
};
