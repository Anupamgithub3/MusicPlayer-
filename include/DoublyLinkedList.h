#pragma once
#include "Song.h"

// Node of the doubly linked list
struct Node {
    Song* song;
    Node* prev;
    Node* next;

    Node(Song* s) : song(s), prev(nullptr), next(nullptr) {}
};

// Doubly Linked List — core data structure for the playlist queue
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
    Node* current;      // currently playing node
    int size;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void addToEnd(Song* song);
    void addToFront(Song* song);
    void insertAfterCurrent(Song* song);
    bool removeByTitle(const std::string& title);

    Node* next();           // move to next song
    Node* prev();           // move to previous song
    Node* getCurrent() const;
    Node* getHead() const;

    bool isEmpty() const;
    int getSize() const;
    void display() const;

    // For shuffle — returns node at given index
    Node* getNodeAt(int index) const;
};
