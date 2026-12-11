#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <SFML/Audio.hpp>

struct SongNode {
    std::string title;
    std::string path;
    SongNode* next;
    SongNode* prev;

    SongNode(std::string t, std::string p) : title(t), path(p), next(nullptr), prev(nullptr) {}
};

class Playlist {
private:
    SongNode* head;
    SongNode* tail;
    SongNode* current;
    sf::Music music;
    float volume;

public:
    Playlist();
    ~Playlist();

    void insertSong(std::string title, std::string path);
    void insertAtFront(std::string title, std::string path);
    bool deleteSong(const std::string& title);
    bool searchSong(const std::string& title);

    void playCurrent();
    void pause();
    void nextSong();
    void prevSong();
    void setVolume(float v);
    float getVolume() const;
    SongNode* getCurrentSong();
    sf::Music& getMusic();
};

#endif

