/**
 * @file adminGenre.cpp
 * @brief Implements genre management using heap sort and file operations.
 *
 * This file provides functions to sort genres, save sorted genres to a file,
 * update genres, and delete genres from a file. The genres are represented
 * as a heap structure for efficient sorting.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#define delay(ms) Sleep(ms) /**< Delay macro for cross-platform compatibility. */
#endif

 /**
  * @brief Heapifies a subtree rooted at the given index in the array.
  *
  * Rearranges the elements of the array to satisfy the heap property.
  *
  * @param arr Array of Genre structures to be heapified.
  * @param n Size of the array.
  * @param i Index of the root element of the subtree.
  */
void heapify(Genre* arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && strcmp(arr[left].genreName, arr[largest].genreName) > 0)
        largest = left;
    if (right < n && strcmp(arr[right].genreName, arr[largest].genreName) > 0)
        largest = right;

    if (largest != i) {
        Genre temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

/**
 * @brief Sorts an array of genres using heap sort.
 *
 * The array is first converted into a max heap, then sorted in ascending order.
 *
 * @param arr Array of Genre structures to sort.
 * @param n Size of the array.
 */
void heapSort(Genre* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        Genre temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

/**
 * @brief Sorts genres and saves the sorted data to a file.
 *
 * Reads genres from a binary file, sorts them using heap sort, and writes
 * the sorted genres back to the file.
 *
 * @param filename Name of the file containing the genres.
 */
void sortAndSaveGenres(const char* filename) {
    FILE* file = fopen(filename, "rb+");
    if (!file) return;

    fseek(file, 0, SEEK_END);
    long size = ftell(file) / sizeof(Genre);
    fseek(file, 0, SEEK_SET);

    Genre* genres = (Genre*)malloc(size * sizeof(Genre));
    if (!genres) {
        fclose(file);
        return;
    }
    for (int i = 0; i < size; i++) {
        fread(&genres[i], sizeof(Genre), 1, file);
    }

    heapSort(genres, size);

    fclose(file);
    file = fopen(filename, "wb");
    if (!file) {
        free(genres);
        return;
    }
    for (int i = 0; i < size; i++) {
        fwrite(&genres[i], sizeof(Genre), 1, file);
    }
    fclose(file);
    free(genres);
}

/**
 * @brief Updates a genre name in the file.
 *
 * Searches for the specified genre in the file and replaces it with a new name.
 *
 * @param fileName Name of the file containing genres.
 * @param updatedGenre The genre name to update.
 * @param newGenre The new genre name to replace the old one.
 */
void updateGenreInFile(const char* fileName, const char* updatedGenre, const char* newGenre) {
    FILE* file = fopen(fileName, "rb+");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    Genre genre;

    while (fread(&genre, sizeof(Genre), 1, file)) {
        if (strcmp(genre.genreName, updatedGenre) == 0) {
            fseek(file, -(long)sizeof(Genre), SEEK_CUR);
            strcpy(genre.genreName, newGenre);
            fwrite(&genre, sizeof(Genre), 1, file);
            break;
        }
    }
    fclose(file);
}

/**
 * @brief Deletes a genre from the file.
 *
 * Searches for the specified genre in the file and clears its data by writing
 * zeros to its location.
 *
 * @param fileName Name of the file containing genres.
 * @param genreToDelete The name of the genre to delete.
 */
void deleteGenreFromFile(const char* fileName, const char* genreToDelete) {
    FILE* file = fopen(fileName, "rb+");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    Genre genre;
    while (fread(&genre, sizeof(Genre), 1, file)) {
        if (strcmp(genre.genreName, genreToDelete) == 0) {
            fseek(file, -(long)sizeof(Genre), SEEK_CUR);
            memset(&genre, 0, sizeof(Genre));
            fwrite(&genre, sizeof(Genre), 1, file);
            break;
        }
    }
    fclose(file);
}
