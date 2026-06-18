CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC = src/main.cpp src/Song.cpp src/DoublyLinkedList.cpp src/Playlist.cpp src/MusicLibrary.cpp src/Player.cpp
OUT = MusicPlayer

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)

clean:
	del $(OUT).exe 2>nul || rm -f $(OUT)
