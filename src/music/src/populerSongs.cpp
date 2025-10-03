/**
 * @file populerSongs.cpp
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
 * @brief Sorts an array of songs by play count and song name.
 *
 * Songs are sorted in descending order of play count. If two songs have the same
 * play count, they are sorted alphabetically by song name.
 *
 * @param songArray Array of Songs to sort.
 * @param count Number of songs in the array.
 * @return Pointer to the sorted array of Songs.
 */
Songs* sortSongs(Songs* songArray, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int diff1 = songArray[j + 1].playCount - songArray[j].playCount;
            int diff2 = strcmp(songArray[j].songName, songArray[j + 1].songName);

            if (diff1 > 0 || (diff1 == 0 && diff2 < 0)) {
                Songs tmpSong = songArray[j];
                songArray[j] = songArray[j + 1];
                songArray[j + 1] = tmpSong;
            }
        }
    }
    return songArray;
}