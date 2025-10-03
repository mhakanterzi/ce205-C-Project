/**
 * @file adminGenreapp.cpp
 * @brief Application-level genre management functionalities.
 *
 * This file includes functions to add, update, and delete genres.
 * The operations involve interacting with the genre file for persistent storage.
 */

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "../../musicapp/header/musicapp.h"
#include "../../music/header/music.h"

 /**
  * @brief Adds a new genre to the system.
  *
  * Prompts the user to input a genre name, writes it to the genre file,
  * and sorts the genres in alphabetical order.
  */
void addGenre() {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    FILE* file = fopen(GENREFILE, "ab");
    if (!file) {
        printf("Error: Genre file not found!\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Genre genre;
    printf("Enter Genre Name: ");
    scanf("%49s", genre.genreName);

    fwrite(&genre, sizeof(genre), 1, file);
    fclose(file);

    sortAndSaveGenres(GENREFILE);

    gotoxy(25, 7);
    printf("Genre added successfully.\n");
    gotoxy(25, 9);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Updates the name of an existing genre.
 *
 * Displays the current list of genres and allows the user to input an old
 * genre name and its replacement. Updates the genre file with the new name.
 */
void editGenre() {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    FILE* file = fopen(GENREFILE, "rb");
    if (!file) {
        printf("Error: Genre file not found!\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Genre genre;
    int i = 0;
    printf("Current Genres:\n");
    while (fread(&genre, sizeof(genre), 1, file) == 1) {
        if (strlen(genre.genreName) > 0) {
            gotoxy(25, 7 + i);
            printf("- %s", genre.genreName);
            i++;
        }
    }
    fclose(file);

    char oldGenre[50];
    char newGenre[50];

    gotoxy(25, 7 + i + 2);
    printf("Enter the name of the genre to update: ");
    scanf("%49s", oldGenre);
    gotoxy(25, 7 + i + 4);
    printf("Enter the new genre name: ");
    scanf("%49s", newGenre);

    updateGenreInFile(GENREFILE, oldGenre, newGenre);

    gotoxy(25, 7 + i + 6);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Deletes a genre from the system.
 *
 * Prompts the user to input the name of a genre to delete, and removes
 * it from the genre file.
 */
void deleteGenre() {
    clear();
    drawBox(20, 3, 80, 20);
    gotoxy(25, 5);

    char deleteGenreName[50];
    printf("Enter the name of the genre to delete: ");
    scanf("%49s", deleteGenreName);

    deleteGenreFromFile(GENREFILE, deleteGenreName);

    gotoxy(25, 9);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}
