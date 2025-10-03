/**
 * @file adminSongsApp.cpp
 * @brief Application-level song management functionalities.
 *
 * This file includes functions to add, update, and delete songs. It interacts with
 * artists, genres, and song data stored in files and linked lists.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../music/header/music.h"
#include "../header/musicapp.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

 /**
  * @brief Adds a new song to the system.
  *
  * Prompts the user to input song details including artist and genre. Validates
  * the artist and genre before adding the song to the list and saving it.
  */
void addSongs() {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    Songs song;
    int artistFound = 0;
    int genreFound = 0;

    gotoxy(25, 6);
    printf("Enter Artist: ");
    scanf("%49s", song.artistName);

    gotoxy(25, 8);
    printf("Enter Genre: ");
    scanf("%49s", song.genreName);

    Artist artist;
    FILE* artistFile = fopen(ARTISTFILE, "rb");
    if (!artistFile) {
        gotoxy(25, 10);
        printf("Error: Artist file not found!\n");
        gotoxy(25, 12);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    while (fread(&artist, sizeof(Artist), 1, artistFile) == 1) {
        if (strcmp(artist.artistName, song.artistName) == 0) {
            artistFound = 1;
            break;
        }
    }
    fclose(artistFile);

    if (!artistFound) {
        gotoxy(25, 10);
        printf("Error: Artist '%s' not found in %s!\n", song.artistName, ARTISTFILE);
        gotoxy(25, 12);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Genre genre;
    FILE* genreFile = fopen(GENREFILE, "rb");
    if (!genreFile) {
        gotoxy(25, 10);
        printf("Error: Genre file not found!\n");
        gotoxy(25, 12);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    while (fread(&genre, sizeof(Genre), 1, genreFile) == 1) {
        if (strcmp(genre.genreName, song.genreName) == 0) {
            genreFound = 1;
            break;
        }
    }
    fclose(genreFile);

    if (!genreFound) {
        gotoxy(25, 10);
        printf("Error: Genre '%s' not found in %s!\n", song.genreName, GENREFILE);
        gotoxy(25, 12);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    gotoxy(25, 10);
    printf("Enter Song Name: ");
    scanf("%49s", song.songName);

    addSongToList(song);
    saveSongs();

    gotoxy(25, 12);
    printf("Song '%s' by '%s' in genre '%s' added successfully!\n",
        song.songName, song.artistName, song.genreName);
    gotoxy(25, 14);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}


/**
 * @brief Updates an existing song in the system.
 *
 * Prompts the user to input the song and artist details, finds the song,
 * and allows editing the song name.
 */
void editSongs() {
    clearList();
    loadSongs();

    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    char songName[50];
    char artistName[50];

    gotoxy(25, 6);
    printf("Enter Song Name to Edit: ");
    scanf("%49s", songName);

    gotoxy(25, 8);
    printf("Enter Artist Name: ");
    scanf("%49s", artistName);

    Songs* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->songName, songName) == 0 && strcmp(current->artistName, artistName) == 0) {
            found = 1;
            break;
        }
        current = current->next;
    }
    if (found) {
        gotoxy(25, 10);
        printf("Enter New Song Name: ");
        scanf("%49s", current->songName);

        saveSongs();
        gotoxy(25, 12);
        printf("Song Updated Successfully!\n");
    }
    else {
        gotoxy(25, 10);
        printf("Song not found.\n");
    }
    gotoxy(25, 14);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Deletes a song from the system.
 *
 * Prompts the user to input the song and artist details, finds the song,
 * removes it from the linked list, and updates the song file.
 */
void deleteSongs() {
    clearList();
    loadSongs();

    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    char songName[50];
    char artistName[50];

    gotoxy(25, 6);
    printf("Enter Song Name to Delete: ");
    scanf("%49s", songName);

    gotoxy(25, 8);
    printf("Enter Artist Name: ");
    scanf("%49s", artistName);

    Songs* current = head;
    int found = 0;
    while (current) {
        if (strcmp(current->songName, songName) == 0 && strcmp(current->artistName, artistName) == 0) {
            found = 1;
            break;
        }
        current = current->next;
    }

    if (found) {
        if (current->prev) {
            current->prev->next = current->next;
        }
        else {
            head = current->next;
        }
        if (current->next) {
            current->next->prev = current->prev;
        }
        else {
            tail = current->prev;
        }
        free(current);

        saveSongs();
        gotoxy(25, 10);
        printf("Song Deleted Successfully!\n");
    }
    else {
        gotoxy(25, 10);
        printf("Song not found.\n");
    }
    gotoxy(25, 12);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}
