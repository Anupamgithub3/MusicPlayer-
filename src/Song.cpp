#include "../include/Song.h"
#include <iostream>
#include <iomanip>

Song::Song(std::string title, std::string artist, std::string album, int duration)
    : title(title), artist(artist), album(album), duration(duration), playCount(0) {}

std::string Song::getFormattedDuration() const {
    int mins = duration / 60;
    int secs = duration % 60;
    std::string secStr = (secs < 10) ? "0" + std::to_string(secs) : std::to_string(secs);
    return std::to_string(mins) + ":" + secStr;
}

void Song::display() const {
    std::cout << std::left
              << std::setw(30) << title
              << std::setw(20) << artist
              << std::setw(20) << album
              << std::setw(8)  << getFormattedDuration()
              << "Plays: " << playCount
              << "\n";
}
