#include "../include/DoublyLinkedList.h"
#include <iostream>

DoublyLinkedList::DoublyLinkedList()
    : head(nullptr), tail(nullptr), current(nullptr), size(0) {}

DoublyLinkedList::~DoublyLinkedList() {
    Node* temp = head;
    while (temp) {
        Node* next = temp->next;
        delete temp;
        temp = next;
    }
}

void DoublyLinkedList::addToEnd(Song* song) {
    Node* newNode = new Node(song);
    if (!head) {
        head = tail = current = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}

void DoublyLinkedList::addToFront(Song* song) {
    Node* newNode = new Node(song);
    if (!head) {
        head = tail = current = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
        if (!current) current = head;
    }
    size++;
}

void DoublyLinkedList::insertAfterCurrent(Song* song) {
    if (!current) { addToEnd(song); return; }
    Node* newNode = new Node(song);
    newNode->prev = current;
    newNode->next = current->next;
    if (current->next) current->next->prev = newNode;
    else tail = newNode;
    current->next = newNode;
    size++;
}

bool DoublyLinkedList::removeByTitle(const std::string& title) {
    Node* temp = head;
    while (temp) {
        if (temp->song->title == title) {
            // Fix current pointer if we're removing the current node
            if (temp == current) {
                if (current->next)      current = current->next;
                else if (current->prev) current = current->prev;
                else                    current = nullptr;
            }
            if (temp->prev) temp->prev->next = temp->next;
            else             head = temp->next;
            if (temp->next) temp->next->prev = temp->prev;
            else             tail = temp->prev;
            delete temp;
            size--;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

Node* DoublyLinkedList::next() {
    if (current && current->next) {
        current = current->next;
        return current;
    }
    return nullptr;
}

Node* DoublyLinkedList::prev() {
    if (current && current->prev) {
        current = current->prev;
        return current;
    }
    return nullptr;
}

Node* DoublyLinkedList::getCurrent() const { return current; }
Node* DoublyLinkedList::getHead() const { return head; }
bool DoublyLinkedList::isEmpty() const { return size == 0; }
int DoublyLinkedList::getSize() const { return size; }

Node* DoublyLinkedList::getNodeAt(int index) const {
    Node* temp = head;
    for (int i = 0; i < index && temp; i++) temp = temp->next;
    return temp;
}

void DoublyLinkedList::display() const {
    if (!head) { std::cout << "  (empty)\n"; return; }
    Node* temp = head;
    int i = 1;
    while (temp) {
        std::cout << "  " << i++ << ". ";
        if (temp == current) std::cout << "[NOW PLAYING] ";
        temp->song->display();
        temp = temp->next;
    }
}
