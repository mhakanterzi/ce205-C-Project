/**
 * @file recomendSongs.cpp
 * @brief Implements functions for sorting, filtering, and analyzing songs.
 *
 * This file includes functionalities to sort songs based on play count, filter
 * songs by genre, and calculate statistics like maximum probes for a genre.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif


 /**
  * @brief Filters songs by a specific genre.
  *
  * Creates a new array containing only the songs that match the specified genre.
  *
  * @param songArray Array of Songs to filter.
  * @param count Number of songs in the array.
  * @param genre The genre to filter by.
  * @param genreCount Pointer to store the number of songs in the filtered array.
  * @return Pointer to the filtered array of Songs.
  */
Songs* filterSongsByGenre(Songs* songArray, int count, const char* genre, int* genreCount) {
    Songs* genreSongs = NULL;
    int genreCapacity = 0;

    *genreCount = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(songArray[i].genreName, genre) == 0) {
            if (genreCapacity == 0) {
                genreCapacity = 10;
                genreSongs = (Songs*)malloc(genreCapacity * sizeof(Songs));
            }
            else if (*genreCount >= genreCapacity) {
                genreCapacity *= 2;
                genreSongs = (Songs*)realloc(genreSongs, genreCapacity * sizeof(Songs));
            }
            genreSongs[(*genreCount)++] = songArray[i];
        }
    }
    return genreSongs;
}

/**
 * @brief Calculates the maximum number of probes for duplicate songs in a genre.
 *
 * Probes represent occurrences of the same song name within the filtered list of songs.
 *
 * @param genreSongs Array of Songs filtered by genre.
 * @param genreCount Number of songs in the filtered array.
 * @return The maximum number of probes for any song in the genre.
 */
int calculateMaxProbes(Songs* genreSongs, int genreCount) {
    int maxProbes = 0;
    for (int i = 0; i < genreCount; i++) {
        int probes = 1;
        for (int j = i + 1; j < genreCount; j++) {
            if (strcmp(genreSongs[i].songName, genreSongs[j].songName) == 0) {
                probes++;
            }
        }
        if (probes > maxProbes) {
            maxProbes = probes;
        }
    }
    return maxProbes;
}