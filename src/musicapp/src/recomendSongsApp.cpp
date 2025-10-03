/**
 * @file recomendSongsApp.cpp
 * @brief Displays recommended songs based on a user-specified genre.
 * 
 * This file includes a function to filter songs by genre and provide 
 * random recommendations to the user.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../music/header/music.h"
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

/**
 * @brief Displays recommended songs based on genre input.
 * 
 * Prompts the user to input a genre with at least 3 characters, filters songs 
 * from the song file by the specified genre, and displays up to 5 randomly selected 
 * songs from the filtered list. If no songs match the specified genre, a message 
 * is displayed to the user.
 */
void recommendedSongs() {
    clear();
    drawBox(20, 3, 80, 20);

    // Open song file
    FILE* file = fopen(SONGFILE, "rb");
    if (!file) {
        gotoxy(25, 6);
        printf("Error: Could not open Songs file!\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    // Load songs into dynamic array
    Songs* songArray = NULL;
    int count = 0, capacity = 0;
    Songs temp;
    while (fread(&temp, sizeof(Songs), 1, file) == 1) {
        if (capacity == 0) {
            capacity = 10;
            songArray = (Songs*)malloc(capacity * sizeof(Songs));
        } else if (count >= capacity) {
            capacity *= 2;
            songArray = (Songs*)realloc(songArray, capacity * sizeof(Songs));
        }
        songArray[count++] = temp;
    }
    fclose(file);

    if (count == 0) {
        gotoxy(25, 6);
        printf("No songs available for recommendation.\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        free(songArray);
        return;
    }

    // Get genre input from user
    char genreInput[50];
    gotoxy(25, 5);
    printf("Enter a genre for recommendations (min 3 chars):");
    int yPrompt = 7;
    do {
        gotoxy(25, yPrompt);
        printf("Genre: ");
        scanf("%s", genreInput);
        if (strlen(genreInput) < 3) {
            gotoxy(25, yPrompt + 1);
            printf("Please enter at least 3 characters.");
        }
    } while (strlen(genreInput) < 3);

    // Filter songs by genre
    int genreCount = 0;
    Songs* genreSongs = filterSongsByGenre(songArray, count, genreInput, &genreCount);

    if (genreCount == 0) {
        gotoxy(25, yPrompt + 2);
        printf("No songs found for genre '%s'.", genreInput);
        free(songArray);
        free(genreSongs);
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    // Generate recommendations
    srand((unsigned int)time(NULL));
    int recommendations = (genreCount < 5) ? genreCount : 5;
    gotoxy(25, yPrompt + 2);
    printf("Recommended Songs for Genre '%s':", genreInput);

    int line = yPrompt + 3;
    for (int i = 0; i < recommendations; i++) {
        int randIndex = rand() % genreCount;
        gotoxy(25, line);
        printf("%d) %s by %s",
               i + 1,
               genreSongs[randIndex].songName,
               genreSongs[randIndex].artistName);
        line++;
    }

    // Clean up memory
    free(songArray);
    free(genreSongs);

    gotoxy(25, line + 1);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}
