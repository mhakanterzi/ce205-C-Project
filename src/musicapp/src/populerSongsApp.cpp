/**
 * @file populerSongsApp.cpp
 * @brief Displays the most popular songs.
 *
 * This file includes a function to list the top 5 popular songs based on
 * their play count. The songs are sorted in descending order of popularity.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../../music/header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

 /**
  * @brief Displays the top 5 most popular songs.
  *
  * Reads the songs from the song file, sorts them by play count, and displays
  * the top 5 songs along with their artist and play count. If there are fewer
  * than 5 songs, all available songs are displayed.
  */
void popularSongs() {
    clear();
    drawBox(20, 3, 80, 20);

    FILE* file = fopen(SONGFILE, "rb");
    if (!file) {
        gotoxy(25, 5);
        printf("Error: Could not open Songs file!\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Songs* songArray = NULL;
    int count = 0, capacity = 0;
    Songs temp;

    // Load songs from file
    while (fread(&temp, sizeof(Songs), 1, file) == 1) {
        if (capacity == 0) {
            capacity = 10;
            songArray = (Songs*)malloc(capacity * sizeof(Songs));
        }
        else if (count >= capacity) {
            capacity *= 2;
            songArray = (Songs*)realloc(songArray, capacity * sizeof(Songs));
        }
        songArray[count++] = temp;
    }
    fclose(file);

    if (count == 0) {
        gotoxy(25, 5);
        printf("No songs found.\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        free(songArray);
        return;
    }

    // Sort songs by play count
    songArray = sortSongs(songArray, count);

    // Display top 5 songs
    gotoxy(25, 5);
    printf("Top 5 Popular Songs:\n");
    for (int i = 0; i < count && i < 5; i++) {
        gotoxy(25, 7 + i);
        printf("%d) %s by %s (Plays: %d)\n", i + 1, songArray[i].songName, songArray[i].artistName, songArray[i].playCount);
    }
    free(songArray);

    gotoxy(25, 13);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}
