#include "../include/MusicLibrary.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <cstdlib>

MusicLibrary::MusicLibrary() : activePlaylist(nullptr) {
    srand(time(nullptr));
}

MusicLibrary::~MusicLibrary() {
    for (auto& pair : songMap)     delete pair.second;
    for (auto& pair : playlistMap) delete pair.second;
}

// ── Song Management ─────────────────────────────────────────────────────────

void MusicLibrary::addSong(const std::string& title, const std::string& artist,
                            const std::string& album, int duration) {
    if (songMap.count(title)) {
        std::cout << "  Song \"" << title << "\" already exists.\n";
        return;
    }
    Song* s = new Song(title, artist, album, duration);
    songMap[title] = s;
    std::cout << "  Added: " << title << " by " << artist << "\n";
}

bool MusicLibrary::removeSong(const std::string& title) {
    auto it = songMap.find(title);
    if (it == songMap.end()) return false;
    delete it->second;
    songMap.erase(it);
    return true;
}

Song* MusicLibrary::searchSong(const std::string& title) const {
    auto it = songMap.find(title);
    return (it != songMap.end()) ? it->second : nullptr;
}

// ── Playlist Management ──────────────────────────────────────────────────────

void MusicLibrary::createPlaylist(const std::string& name) {
    if (playlistMap.count(name)) {
        std::cout << "  Playlist \"" << name << "\" already exists.\n";
        return;
    }
    playlistMap[name] = new Playlist(name);
    std::cout << "  Playlist \"" << name << "\" created.\n";
}

bool MusicLibrary::deletePlaylist(const std::string& name) {
    auto it = playlistMap.find(name);
    if (it == playlistMap.end()) return false;
    if (activePlaylist == it->second) activePlaylist = nullptr;
    delete it->second;
    playlistMap.erase(it);
    return true;
}

bool MusicLibrary::addSongToPlaylist(const std::string& songTitle,
                                      const std::string& playlistName) {
    Song* s = searchSong(songTitle);
    if (!s) { std::cout << "  Song not found in library.\n"; return false; }

    auto it = playlistMap.find(playlistName);
    if (it == playlistMap.end()) { std::cout << "  Playlist not found.\n"; return false; }

    it->second->addSong(s);
    std::cout << "  Added \"" << songTitle << "\" to playlist \"" << playlistName << "\"\n";
    return true;
}

void MusicLibrary::setActivePlaylist(const std::string& name) {
    auto it = playlistMap.find(name);
    if (it == playlistMap.end()) {
        std::cout << "  Playlist not found.\n"; return;
    }
    activePlaylist = it->second;
    std::cout << "  Active playlist set to: " << name << "\n";
}

Playlist* MusicLibrary::getActivePlaylist() const { return activePlaylist; }

// ── Playback ─────────────────────────────────────────────────────────────────

void MusicLibrary::playNext() {
    if (!activePlaylist) { std::cout << "  No active playlist.\n"; return; }
    Song* s = activePlaylist->playNext();
    if (s) {
        rebuildTopCharts();
        std::cout << "\n  ▶  Now Playing: " << s->title << " — " << s->artist << "\n";
    } else {
        std::cout << "  End of playlist.\n";
    }
}

void MusicLibrary::playPrev() {
    if (!activePlaylist) { std::cout << "  No active playlist.\n"; return; }
    Song* s = activePlaylist->playPrev();
    if (s) std::cout << "\n  ◀  Playing: " << s->title << " — " << s->artist << "\n";
    else   std::cout << "  No previous song.\n";
}

void MusicLibrary::displayNowPlaying() const {
    if (!activePlaylist) { std::cout << "  No active playlist.\n"; return; }
    Song* s = activePlaylist->getCurrentSong();
    if (s) {
        std::cout << "\n  ♪  Now Playing\n";
        std::cout << "  " << std::string(50, '=') << "\n";
        std::cout << "  Title  : " << s->title   << "\n";
        std::cout << "  Artist : " << s->artist  << "\n";
        std::cout << "  Album  : " << s->album   << "\n";
        std::cout << "  Length : " << s->getFormattedDuration() << "\n";
        std::cout << "  Plays  : " << s->playCount << "\n";
        std::cout << "  Shuffle: " << (activePlaylist->isShuffleOn() ? "ON" : "OFF")
                  << "  |  Repeat: " << (activePlaylist->isRepeatOn() ? "ON" : "OFF") << "\n";
        std::cout << "  " << std::string(50, '=') << "\n";
    } else {
        std::cout << "  Nothing playing.\n";
    }
}

// ── Display ───────────────────────────────────────────────────────────────────

void MusicLibrary::displayAllSongs() const {
    std::cout << "\n  === All Songs in Library (" << songMap.size() << ") ===\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    std::cout << "  " << std::left
              << std::setw(30) << "Title"
              << std::setw(20) << "Artist"
              << std::setw(20) << "Album"
              << std::setw(8)  << "Length"
              << "Plays\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    for (auto& pair : songMap) {
        std::cout << "  ";
        pair.second->display();
    }
    std::cout << "  " << std::string(90, '-') << "\n";
}

void MusicLibrary::displayAllPlaylists() const {
    std::cout << "\n  === Playlists ===\n";
    if (playlistMap.empty()) { std::cout << "  No playlists.\n"; return; }
    for (auto& pair : playlistMap) {
        std::cout << "  • " << pair.first
                  << " (" << pair.second->getSize() << " songs)";
        if (activePlaylist == pair.second) std::cout << "  [ACTIVE]";
        std::cout << "\n";
    }
}

void MusicLibrary::rebuildTopCharts() {
    // Rebuild priority queue with latest play counts
    while (!topCharts.empty()) topCharts.pop();
    for (auto& pair : songMap) topCharts.push(pair.second);
}

void MusicLibrary::displayTopCharts() {
    rebuildTopCharts();
    std::cout << "\n  === Top Charts (Most Played) ===\n";
    std::cout << "  " << std::string(90, '-') << "\n";

    auto tempQueue = topCharts; // copy so we don't destroy original
    int rank = 1;
    while (!tempQueue.empty() && rank <= 10) {
        Song* s = tempQueue.top(); tempQueue.pop();
        if (s->playCount == 0) break;
        std::cout << "  #" << rank++ << "  ";
        s->display();
    }
    if (rank == 1) std::cout << "  No songs played yet.\n";
    std::cout << "  " << std::string(90, '-') << "\n";
}

// ── Sort ─────────────────────────────────────────────────────────────────────

void MusicLibrary::sortByTitle() {
    std::vector<Song*> songs;
    for (auto& p : songMap) songs.push_back(p.second);
    std::sort(songs.begin(), songs.end(),
              [](Song* a, Song* b){ return a->title < b->title; });
    std::cout << "\n  === Sorted by Title ===\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    for (auto s : songs) { std::cout << "  "; s->display(); }
    std::cout << "  " << std::string(90, '-') << "\n";
}

void MusicLibrary::sortByArtist() {
    std::vector<Song*> songs;
    for (auto& p : songMap) songs.push_back(p.second);
    std::sort(songs.begin(), songs.end(),
              [](Song* a, Song* b){ return a->artist < b->artist; });
    std::cout << "\n  === Sorted by Artist ===\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    for (auto s : songs) { std::cout << "  "; s->display(); }
    std::cout << "  " << std::string(90, '-') << "\n";
}

void MusicLibrary::sortByPlayCount() {
    std::vector<Song*> songs;
    for (auto& p : songMap) songs.push_back(p.second);
    std::sort(songs.begin(), songs.end(),
              [](Song* a, Song* b){ return a->playCount > b->playCount; });
    std::cout << "\n  === Sorted by Most Played ===\n";
    std::cout << "  " << std::string(90, '-') << "\n";
    for (auto s : songs) { std::cout << "  "; s->display(); }
    std::cout << "  " << std::string(90, '-') << "\n";
}
