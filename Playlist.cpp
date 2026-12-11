#include "Playlist.h"
#include <iostream>

Playlist::Playlist() {
    head = tail = current = nullptr;
    volume = 50.0f;
}

Playlist::~Playlist() {
    SongNode* temp = head;
    while (temp) {
        SongNode* next = temp->next;
        delete temp;
        temp = next;
    }
}

void Playlist::insertSong(std::string title, std::string path) {
    SongNode* newNode = new SongNode(title, path);
    if (!head) {
        head = tail = current = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void Playlist::insertAtFront(std::string title, std::string path) {
    SongNode* newNode = new SongNode(title, path);
    if (!head) {
        head = tail = current = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
}

bool Playlist::deleteSong(const std::string& title) {
    SongNode* temp = head;
    while (temp) {
        if (temp->title == title) {
            if (temp == current) current = temp->next ? temp->next : temp->prev;
            if (temp == head) head = temp->next;
            if (temp == tail) tail = temp->prev;
            if (temp->prev) temp->prev->next = temp->next;
            if (temp->next) temp->next->prev = temp->prev;
            delete temp;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

bool Playlist::searchSong(const std::string& title) {
    SongNode* temp = head;
    while (temp) {
        if (temp->title == title) {
            current = temp;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void Playlist::playCurrent() {
    if (!current) return;
    if (!music.openFromFile(current->path)) {
        std::cerr << "Error: " << current->path << " not found!\n";
        return;
    }
    music.setVolume(volume);
    music.play();
}

void Playlist::pause() {
    if (music.getStatus() == sf::Music::Playing)
        music.pause();
    else
        music.play();
}

void Playlist::nextSong() {
    if (current && current->next) {
        current = current->next;
        playCurrent();
    }
}

void Playlist::prevSong() {
    if (current && current->prev) {
        current = current->prev;
        playCurrent();
    }
}

void Playlist::setVolume(float v) {
    volume = std::max(0.f, std::min(100.f, v));
    music.setVolume(volume);
}

float Playlist::getVolume() const {
    return volume;
}

SongNode* Playlist::getCurrentSong() {
    return current;
}

sf::Music& Playlist::getMusic() {
    return music;
}

