#include "../include/Playlist.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Playlist::Playlist(std::string name)
    : name(name), shuffleMode(false), repeatMode(false) {
    queue = new DoublyLinkedList();
}

Playlist::~Playlist() {
    delete queue;
}

void Playlist::addSong(Song* song) {
    queue->addToEnd(song);
}

bool Playlist::removeSong(const std::string& title) {
    return queue->removeByTitle(title);
}

Song* Playlist::playNext() {
    if (queue->isEmpty()) return nullptr;

    // Push current to history before moving
    if (queue->getCurrent()) {
        queue->getCurrent()->song->playCount++;
        history.push(queue->getCurrent()->song);
    }

    if (shuffleMode) {
        // Pick a random index from the list
        int randIndex = rand() % queue->getSize();
        Node* randNode = queue->getNodeAt(randIndex);
        if (randNode) return randNode->song;
    }

    Node* nextNode = queue->next();
    if (!nextNode && repeatMode) {
        // Wrap to beginning
        nextNode = queue->getHead();
    }
    return nextNode ? nextNode->song : nullptr;
}

Song* Playlist::playPrev() {
    // Pop from history stack — go back to last played
    if (!history.empty()) {
        Song* lastSong = history.top();
        history.pop();
        return lastSong;
    }
    // Fallback: move linked list backward
    Node* prevNode = queue->prev();
    return prevNode ? prevNode->song : nullptr;
}

Song* Playlist::getCurrentSong() const {
    Node* curr = queue->getCurrent();
    return curr ? curr->song : nullptr;
}

void Playlist::toggleShuffle() {
    shuffleMode = !shuffleMode;
    std::cout << "  Shuffle " << (shuffleMode ? "ON" : "OFF") << "\n";
}

void Playlist::toggleRepeat() {
    repeatMode = !repeatMode;
    std::cout << "  Repeat " << (repeatMode ? "ON" : "OFF") << "\n";
}

void Playlist::displayQueue() const {
    std::cout << "\n  === Playlist: " << name << " ===\n";
    std::cout << "  Shuffle: " << (shuffleMode ? "ON" : "OFF")
              << "  |  Repeat: " << (repeatMode ? "ON" : "OFF") << "\n\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    queue->display();
    std::cout << "  " << std::string(90, '-') << "\n";
}

void Playlist::displayHistory() const {
    std::cout << "\n  === Recently Played (most recent first) ===\n";
    if (history.empty()) {
        std::cout << "  No history yet.\n";
        return;
    }
    // Copy stack to display without destroying it
    std::stack<Song*> temp = history;
    int i = 1;
    while (!temp.empty()) {
        std::cout << "  " << i++ << ". ";
        temp.top()->display();
        temp.pop();
    }
}

std::string Playlist::getName() const { return name; }
int Playlist::getSize() const { return queue->getSize(); }
bool Playlist::isShuffleOn() const { return shuffleMode; }
bool Playlist::isRepeatOn() const { return repeatMode; }

std::vector<Song*> Playlist::getAllSongs() const {
    std::vector<Song*> songs;
    Node* temp = queue->getHead();
    while (temp) {
        songs.push_back(temp->song);
        temp = temp->next;
    }
    return songs;
}
