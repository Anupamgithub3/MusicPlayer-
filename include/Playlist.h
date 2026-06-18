#pragma once
#include "DoublyLinkedList.h"
#include <string>
#include <stack>
#include <vector>

class Playlist {
private:
    std::string name;
    DoublyLinkedList* queue;        // doubly linked list for song order
    std::stack<Song*> history;      // stack — recently played (LIFO)
    bool shuffleMode;
    bool repeatMode;

public:
    Playlist(std::string name);
    ~Playlist();

    void addSong(Song* song);
    bool removeSong(const std::string& title);

    Song* playNext();
    Song* playPrev();
    Song* getCurrentSong() const;

    void toggleShuffle();
    void toggleRepeat();

    void displayQueue() const;
    void displayHistory() const;

    std::string getName() const;
    int getSize() const;
    bool isShuffleOn() const;
    bool isRepeatOn() const;

    // Returns all songs as vector for search/sort
    std::vector<Song*> getAllSongs() const;
};
