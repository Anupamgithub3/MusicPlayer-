# C++ Music Player

A terminal-based music player built in C++ demonstrating OOP design and multiple data structures.

## Data Structures Used

| Structure | Where | Why |
|---|---|---|
| **Doubly Linked List** | Playlist queue | O(1) next/prev song navigation |
| **Stack** | Play history | LIFO — most recent song on top for "go back" |
| **unordered_map** | Song library, Playlist map | O(1) lookup by title/name |
| **priority_queue** | Top Charts | Max-heap by play count |
| **vector** | Sort display | STL sort with custom comparators |

## OOP Design

```
Song                  — data class, holds title/artist/album/duration/playCount
Node                  — linked list node wrapping a Song*
DoublyLinkedList      — core queue with prev/next/current pointer
Playlist              — owns a DoublyLinkedList + history stack + shuffle/repeat
MusicLibrary          — owns all Songs and Playlists via unordered_maps
Player                — top-level controller, UI event loop
SongComparator        — functor for priority_queue ordering
```

## Features

- Add / remove / search songs
- Create multiple playlists
- Next / Previous with doubly linked list
- Recently Played history (stack)
- Shuffle mode (random index from list)
- Repeat mode (wraps to head)
- Top Charts (priority queue by play count)
- Sort by title / artist / most played
- Pre-loaded with 10 sample songs

## Build & Run

```bash
# Using Makefile
make
./MusicPlayer

# Manual compile
g++ -std=c++17 src/*.cpp -o MusicPlayer
./MusicPlayer
```

## Project Structure

```
MusicPlayer-CPP/
├── include/
│   ├── Song.h
│   ├── DoublyLinkedList.h
│   ├── Playlist.h
│   ├── MusicLibrary.h
│   └── Player.h
├── src/
│   ├── Song.cpp
│   ├── DoublyLinkedList.cpp
│   ├── Playlist.cpp
│   ├── MusicLibrary.cpp
│   ├── Player.cpp
│   └── main.cpp
├── Makefile
└── README.md
```
