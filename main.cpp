#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include "Playlist.h"

struct Button {
    sf::RectangleShape box;
    sf::Text label;
};

bool isMouseOver(const sf::RectangleShape& box, sf::Vector2i mousePos) {
    return box.getGlobalBounds().contains((float)mousePos.x, (float)mousePos.y);
}

int main() {
    Playlist playlist;

    playlist.insertSong("Song One", "songs/song1.wav");
    playlist.insertSong("Song Two", "songs/song2.wav");
    playlist.insertSong("Song Three", "songs/song3.wav");

    sf::RenderWindow window(sf::VideoMode(800, 700), "Music Player");

    sf::Font font;
    if (!font.loadFromFile("fonts/arial.ttf")) {
        std::cerr << "Could not load font\n";
        return -1;
    }

    sf::Text title("Music Player", font, 28);
    title.setPosition(200, 20);
    title.setFillColor(sf::Color::Cyan);

    std::vector<std::string> options = {
        "Add Song", "Remove Song", "Show Playlist",
        "Play Current", "Play Next File", "Play Previous File",
        "Play First File", "Play Last File", "Pause", "Exit"
    };

    std::vector<sf::Text> menuItems;
    std::vector<Button> playButtons;
    float y = 100;

    for (size_t i = 0; i < options.size(); ++i) {
        sf::Text item(options[i], font, 22);
        item.setPosition(100, y);
        item.setFillColor(sf::Color::White);
        menuItems.push_back(item);

        // Add a play button in front of certain options
        if (i >= 3 && i <= 7) { // play current to play last
            sf::RectangleShape rect(sf::Vector2f(20, 20));
            rect.setFillColor(sf::Color::Green);
            rect.setPosition(70, y + 5);
            playButtons.push_back({rect, item});
        }

        y += 40;
    }

    sf::Text inputBox("", font, 20);
    inputBox.setPosition(100, 550);
    inputBox.setFillColor(sf::Color::Yellow);
    std::string userInput = "";
    bool enteringInput = false;
    std::string inputMode = "";  // "add" or "remove"
    std::string message = "";

    std::vector<sf::Text> playlistText; // For showing playlist

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (enteringInput && event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b' && !userInput.empty()) {
                    userInput.pop_back();
                } else if (event.text.unicode == '\r') {
                    if (inputMode == "add") {
                        std::string path = "songs/" + userInput + ".wav";
                        playlist.insertSong(userInput, path);
                        message = "Song added: " + userInput;
                    } else if (inputMode == "remove") {
                        bool success = playlist.deleteSong(userInput);
                        message = success ? "Deleted: " + userInput : "Song not found: " + userInput;
                    }
                    userInput = "";
                    enteringInput = false;
                    inputMode = "";
                } else if (event.text.unicode < 128) {
                    userInput += static_cast<char>(event.text.unicode);
                }
                inputBox.setString("Input: " + userInput);
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                // Handle play buttons
                for (size_t i = 0; i < playButtons.size(); ++i) {
                    if (isMouseOver(playButtons[i].box, mousePos)) {
                        int index = i + 3; // play current starts at index 3
                        switch (index) {
                          case 3: {
    playlist.playCurrent();
    SongNode* song = playlist.getCurrentSong();
    if (song)
        message = "Now Playing (Current): " + song->title;
    break;
}
case 4: {
    playlist.nextSong();
    SongNode* song = playlist.getCurrentSong();
    if (song)
        message = "Now Playing (Next): " + song->title;
    break;
}
case 5: {
    playlist.prevSong();
    SongNode* song = playlist.getCurrentSong();
    if (song)
        message = "Now Playing (Previous): " + song->title;
    break;
}
case 6: {
    SongNode* temp = playlist.getCurrentSong();
    while (temp && temp->prev) temp = temp->prev;
    if (temp) {
        playlist.searchSong(temp->title);
        playlist.playCurrent();
        message = "Now Playing (First): " + temp->title;
    }
    break;
}
case 7: {
    SongNode* temp = playlist.getCurrentSong();
    while (temp && temp->next) temp = temp->next;
    if (temp) {
        playlist.searchSong(temp->title);
        playlist.playCurrent();
        message = "Now Playing (Last): " + temp->title;
    }
    break;
}

                        }
                    }
                }

                // Handle normal menu clicks
                for (size_t i = 0; i < menuItems.size(); ++i) {
                    if (menuItems[i].getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        std::string selected = options[i];
                        if (selected == "Add Song") {
                            enteringInput = true;
                            inputMode = "add";
                            userInput = "";
                            inputBox.setString("Enter song name (without .wav): ");
                        } else if (selected == "Remove Song") {
                            enteringInput = true;
                            inputMode = "remove";
                            userInput = "";
                            inputBox.setString("Enter song title to remove: ");
                        } else if (selected == "Show Playlist") {
                            playlistText.clear();
                            SongNode* temp = playlist.getCurrentSong();
                            while (temp && temp->prev) temp = temp->prev;
                            float listY = 420;
                            while (temp) {
                                sf::Text songText(temp->title, font, 18);
                                songText.setPosition(400, listY);
                                songText.setFillColor(sf::Color::White);
                                playlistText.push_back(songText);
                                listY += 25;
                                temp = temp->next;
                            }
                        } else if (selected == "Pause") {
                            playlist.pause();
                        } else if (selected == "Exit") {
                            window.close();
                        }
                    }
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        for (auto& item : menuItems) window.draw(item);
        for (auto& btn : playButtons) window.draw(btn.box);
        if (enteringInput) window.draw(inputBox);

        if (!message.empty()) {
            sf::Text msgText(message, font, 18);
            msgText.setPosition(100, 510);
            msgText.setFillColor(sf::Color::Green);
            window.draw(msgText);
        }

        for (auto& songItem : playlistText) window.draw(songItem);
        window.display();
    }

    return 0;
}

