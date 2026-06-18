#pragma once
#include "Song.h"
#include "Playlist.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <queue>

// Comparator for most-played priority queue
struct SongComparator {
    bool operator()(Song* a, Song* b) {
        return a->playCount < b->playCount; // max-heap by playCount
    }
};

class MusicLibrary {
private:
    // unordered_map — O(1) lookup by song title
    std::unordered_map<std::string, Song*> songMap;

    // unordered_map — O(1) lookup of playlists by name
    std::unordered_map<std::string, Playlist*> playlistMap;

    // priority_queue — top played songs for "Top Charts" feature
    std::priority_queue<Song*, std::vector<Song*>, SongComparator> topCharts;

    Playlist* activePlaylist;

    void rebuildTopCharts();

public:
    MusicLibrary();
    ~MusicLibrary();

    // Song management
    void addSong(const std::string& title, const std::string& artist,
                 const std::string& album, int duration);
    bool removeSong(const std::string& title);
    Song* searchSong(const std::string& title) const;

    // Playlist management
    void createPlaylist(const std::string& name);
    bool deletePlaylist(const std::string& name);
    bool addSongToPlaylist(const std::string& songTitle, const std::string& playlistName);
    void setActivePlaylist(const std::string& name);
    Playlist* getActivePlaylist() const;

    // Playback
    void playNext();
    void playPrev();
    void displayNowPlaying() const;

    // Display
    void displayAllSongs() const;
    void displayAllPlaylists() const;
    void displayTopCharts();

    // Sort
    void sortByTitle();
    void sortByArtist();
    void sortByPlayCount();
};
