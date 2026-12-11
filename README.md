# Music Player (SFML + Doubly Linked List)

A small desktop music player I made for my Data Structures course (4th semester).
The playlist is a **doubly linked list** that I wrote myself (`Playlist.h` / `Playlist.cpp`), and the window and audio use SFML.

## Features
- Add a song by name, remove a song by title
- Show the whole playlist
- Play current, next, previous, first and last song
- Pause / resume

## Data structure part
Each song is a node (`SongNode`) with `title`, `path`, `next` and `prev`. `Playlist` keeps `head`, `tail` and `current` pointers and has:
- `insertSong` (at the end), `insertAtFront`
- `deleteSong` (by title), `searchSong` (by title, also makes it the current song)
- `nextSong`, `prevSong`, `playCurrent`, `pause`, `setVolume`

## Setup
The song files and font are **not** included in this repo (the songs are big and the font is Arial).
1. Put your own `.wav` files in `songs/`. The program starts with `song1.wav`, `song2.wav` and `song3.wav`, so either use those names or change the three `insertSong` lines at the top of `main()`.
2. Put a TrueType font at `fonts/arial.ttf` (any `.ttf` works if you change the file name in `main.cpp`).

## Build
I used Dev-C++ with SFML 2.4.x (MinGW). Link `-lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system`:

```
g++ main.cpp Playlist.cpp -o musicPlayer -I<path-to-SFML>/include -L<path-to-SFML>/lib -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
```

Copy the SFML DLLs next to the exe and run it from the project folder.

## Limitations
- "Add Song" only adds `songs/<name>.wav` to the end of the list, it doesn't check the file exists
- Next/previous do nothing at the ends of the list (no looping)
- The song doesn't automatically move on when it finishes
