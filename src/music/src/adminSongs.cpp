 /**
  * @file adminSongs.cpp
  * @brief Manages a doubly linked list of songs, providing functionality
  * to load, save, and manage songs in memory.
  *
  * This file includes functions to clear the list, add songs, and handle
  * file operations for loading and saving song data.
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

 /**
  * @brief Pointer to the head of the doubly linked list of songs.
  */
Songs* head = NULL;

/**
 * @brief Pointer to the tail of the doubly linked list of songs.
 */
Songs* tail = NULL;

/**
 * @brief Clears the linked list of songs.
 *
 * Frees all memory allocated for the songs in the list and resets the head
 * and tail pointers to NULL.
 */
void clearList() {
    Songs* current = head;
    while (current != NULL) {
        Songs* temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
    tail = NULL;
}

/**
 * @brief Adds a song to the doubly linked list.
 *
 * Allocates memory for a new song, initializes its fields, and appends it
 * to the end of the list.
 *
 * @param song The song to add to the list.
 */
void addSongToList(Songs song) {
    Songs* newSong = (Songs*)malloc(sizeof(Songs));
    *newSong = song;
    newSong->playCount = 0; /**< Resets the play count for the new song. */
    newSong->next = NULL;
    newSong->prev = NULL;

    if (head == NULL) {
        head = tail = newSong;
    }
    else {
        tail->next = newSong;
        newSong->prev = tail;
        tail = newSong;
    }
}

/**
 * @brief Loads songs from a file into the linked list.
 *
 * Reads song data from a binary file and populates the doubly linked list.
 * Any existing list data is cleared before loading new data.
 */
void loadSongs() {
    clearList(); /**< Clears the current list before loading new data. */
    FILE* file = fopen(SONGFILE, "rb");
    if (!file) return;

    Songs song;
    while (fread(&song, sizeof(Songs), 1, file) == 1) {
        addSongToList(song);
    }
    fclose(file);
}

/**
 * @brief Saves the linked list of songs to a file.
 *
 * Writes the data of each song in the list to a binary file. Overwrites any
 * existing data in the file.
 */
void saveSongs() {
    FILE* file = fopen(SONGFILE, "wb");
    if (!file) return;

    Songs* current = head;
    while (current) {
        fwrite(current, sizeof(Songs), 1, file);
        current = current->next;
    }
    fclose(file);
}
