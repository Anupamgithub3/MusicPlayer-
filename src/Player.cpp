#include "../include/Player.h"
#include <iostream>
#include <limits>

Player::Player() {
    library = new MusicLibrary();

    // Preload some sample songs so it works out of the box
    library->addSong("Blinding Lights",    "The Weeknd",    "After Hours",      200);
    library->addSong("Shape of You",       "Ed Sheeran",    "Divide",           234);
    library->addSong("Bohemian Rhapsody",  "Queen",         "A Night at Opera", 354);
    library->addSong("Hotel California",   "Eagles",        "Hell Freezes Over",391);
    library->addSong("Stairway to Heaven", "Led Zeppelin",  "Led Zeppelin IV",  482);
    library->addSong("Smells Like Teen",   "Nirvana",       "Nevermind",        301);
    library->addSong("Rolling in Deep",    "Adele",         "21",               228);
    library->addSong("Uptown Funk",        "Bruno Mars",    "Uptown Special",   270);
    library->addSong("Lose Yourself",      "Eminem",        "8 Mile",           326);
    library->addSong("Believer",           "Imagine Dragons","Evolve",          204);

    library->createPlaylist("Favourites");
    library->createPlaylist("Workout");

    library->addSongToPlaylist("Blinding Lights",   "Favourites");
    library->addSongToPlaylist("Bohemian Rhapsody", "Favourites");
    library->addSongToPlaylist("Stairway to Heaven","Favourites");
    library->addSongToPlaylist("Believer",          "Favourites");

    library->addSongToPlaylist("Uptown Funk",  "Workout");
    library->addSongToPlaylist("Lose Yourself","Workout");
    library->addSongToPlaylist("Smells Like Teen","Workout");

    library->setActivePlaylist("Favourites");
}

Player::~Player() {
    delete library;
}

void Player::clearScreen() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Player::pause() const {
    std::cout << "\n  Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Player::showMainMenu() const {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════╗\n";
    std::cout << "  ║       C++ MUSIC PLAYER  ♪            ║\n";
    std::cout << "  ╚══════════════════════════════════════╝\n\n";
    std::cout << "  1. Library\n";
    std::cout << "  2. Playlists\n";
    std::cout << "  3. Playback Controls\n";
    std::cout << "  4. Sort Songs\n";
    std::cout << "  5. Top Charts\n";
    std::cout << "  0. Exit\n\n";
    std::cout << "  Choice: ";
}

void Player::showLibraryMenu() {
    int choice;
    do {
        clearScreen();
        std::cout << "\n  === LIBRARY ===\n";
        std::cout << "  1. View all songs\n";
        std::cout << "  2. Add a song\n";
        std::cout << "  3. Remove a song\n";
        std::cout << "  4. Search a song\n";
        std::cout << "  0. Back\n\n";
        std::cout << "  Choice: ";
        std::cin >> choice;

        if (choice == 1) {
            library->displayAllSongs();
            pause();
        } else if (choice == 2) {
            handleAddSong();
            pause();
        } else if (choice == 3) {
            std::string title;
            std::cout << "  Enter song title to remove: ";
            std::cin.ignore(); std::getline(std::cin, title);
            library->removeSong(title)
                ? std::cout << "  Removed.\n"
                : std::cout << "  Not found.\n";
            pause();
        } else if (choice == 4) {
            std::string title;
            std::cout << "  Enter song title to search: ";
            std::cin.ignore(); std::getline(std::cin, title);
            Song* s = library->searchSong(title);
            if (s) { std::cout << "  Found:\n  "; s->display(); }
            else    std::cout << "  Not found.\n";
            pause();
        }
    } while (choice != 0);
}

void Player::showPlaylistMenu() {
    int choice;
    do {
        clearScreen();
        std::cout << "\n  === PLAYLISTS ===\n";
        std::cout << "  1. View all playlists\n";
        std::cout << "  2. Create playlist\n";
        std::cout << "  3. Add song to playlist\n";
        std::cout << "  4. Set active playlist\n";
        std::cout << "  5. View active playlist queue\n";
        std::cout << "  6. View recently played history\n";
        std::cout << "  7. Toggle shuffle\n";
        std::cout << "  8. Toggle repeat\n";
        std::cout << "  0. Back\n\n";
        std::cout << "  Choice: ";
        std::cin >> choice;

        if (choice == 1) {
            library->displayAllPlaylists(); pause();
        } else if (choice == 2) {
            handleCreatePlaylist(); pause();
        } else if (choice == 3) {
            handleAddToPlaylist(); pause();
        } else if (choice == 4) {
            handleSetActivePlaylist(); pause();
        } else if (choice == 5) {
            Playlist* p = library->getActivePlaylist();
            if (p) p->displayQueue();
            else std::cout << "  No active playlist.\n";
            pause();
        } else if (choice == 6) {
            Playlist* p = library->getActivePlaylist();
            if (p) p->displayHistory();
            else std::cout << "  No active playlist.\n";
            pause();
        } else if (choice == 7) {
            Playlist* p = library->getActivePlaylist();
            if (p) p->toggleShuffle();
            else std::cout << "  No active playlist.\n";
            pause();
        } else if (choice == 8) {
            Playlist* p = library->getActivePlaylist();
            if (p) p->toggleRepeat();
            else std::cout << "  No active playlist.\n";
            pause();
        }
    } while (choice != 0);
}

void Player::showPlaybackMenu() {
    int choice;
    do {
        clearScreen();
        std::cout << "\n  === PLAYBACK ===\n";
        library->displayNowPlaying();
        std::cout << "\n  1. Play Next  ▶▶\n";
        std::cout << "  2. Play Prev  ◀◀\n";
        std::cout << "  0. Back\n\n";
        std::cout << "  Choice: ";
        std::cin >> choice;

        if      (choice == 1) { library->playNext(); pause(); }
        else if (choice == 2) { library->playPrev(); pause(); }
    } while (choice != 0);
}

void Player::showSortMenu() {
    int choice;
    clearScreen();
    std::cout << "\n  === SORT ===\n";
    std::cout << "  1. Sort by Title\n";
    std::cout << "  2. Sort by Artist\n";
    std::cout << "  3. Sort by Most Played\n";
    std::cout << "  Choice: ";
    std::cin >> choice;
    if      (choice == 1) library->sortByTitle();
    else if (choice == 2) library->sortByArtist();
    else if (choice == 3) library->sortByPlayCount();
    pause();
}

void Player::handleAddSong() {
    std::string title, artist, album;
    int mins, secs;
    std::cin.ignore();
    std::cout << "  Title  : "; std::getline(std::cin, title);
    std::cout << "  Artist : "; std::getline(std::cin, artist);
    std::cout << "  Album  : "; std::getline(std::cin, album);
    std::cout << "  Duration (mins secs): "; std::cin >> mins >> secs;
    library->addSong(title, artist, album, mins * 60 + secs);
}

void Player::handleCreatePlaylist() {
    std::string name;
    std::cin.ignore();
    std::cout << "  Playlist name: "; std::getline(std::cin, name);
    library->createPlaylist(name);
}

void Player::handleAddToPlaylist() {
    std::string song, playlist;
    std::cin.ignore();
    library->displayAllSongs();
    std::cout << "  Song title    : "; std::getline(std::cin, song);
    library->displayAllPlaylists();
    std::cout << "  Playlist name : "; std::getline(std::cin, playlist);
    library->addSongToPlaylist(song, playlist);
}

void Player::handleSetActivePlaylist() {
    std::string name;
    std::cin.ignore();
    library->displayAllPlaylists();
    std::cout << "  Enter playlist name: "; std::getline(std::cin, name);
    library->setActivePlaylist(name);
}

void Player::run() {
    int choice;
    do {
        clearScreen();
        library->displayNowPlaying();
        showMainMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: showLibraryMenu();   break;
            case 2: showPlaylistMenu();  break;
            case 3: showPlaybackMenu();  break;
            case 4: showSortMenu();      break;
            case 5:
                library->displayTopCharts();
                pause();
                break;
            case 0:
                std::cout << "\n  Goodbye! ♪\n\n";
                break;
            default:
                std::cout << "  Invalid option.\n";
        }
    } while (choice != 0);
}
