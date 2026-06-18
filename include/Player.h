#pragma once
#include "MusicLibrary.h"

// Player — top-level controller, handles the UI loop
class Player {
private:
    MusicLibrary* library;

    void showMainMenu() const;
    void showLibraryMenu();
    void showPlaylistMenu();
    void showPlaybackMenu();
    void showSortMenu();

    void handleAddSong();
    void handleCreatePlaylist();
    void handleAddToPlaylist();
    void handleSetActivePlaylist();

    void clearScreen() const;
    void pause() const;

public:
    Player();
    ~Player();

    void run();     // main event loop
};
