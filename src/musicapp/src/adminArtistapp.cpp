/**
 * @file adminArtistapp.cpp
 * @brief Application-level artist management functionalities.
 *
 * This file includes functions to add, update, and delete artists.
 * The functions interact with the hash table for efficient lookups and with
 * the artist file for persistent storage.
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
  * @brief Adds a new artist to the system.
  *
  * Prompts the user to input an artist name, inserts the artist into the hash table,
  * and saves it to the artist file.
  */
void addArtist() {
    clear();
    drawBox(20, 3, 80, 18);
    gotoxy(25, 5);

    FILE* file = fopen(ARTISTFILE, "ab");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    Artist artist;
    printf("Enter Artist Name: ");
    if (scanf("%49s", artist.artistName) != 1) {
        gotoxy(25, 7);
        printf("Error: Failed to read artist name.\n");
        fclose(file);
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    insertHashTable(artist);

    if (fwrite(&artist, sizeof(artist), 1, file) != 1) {
        gotoxy(25, 7);
        printf("Error: Could not write artist data to file.\n");
    }
    else {
        gotoxy(25, 7);
        printf("Artist added successfully.\n");
    }
    fclose(file);

    gotoxy(25, 9);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Edits an existing artist's name.
 *
 * Prompts the user to select an artist, then allows updating their name in the
 * hash table and the artist file.
 */
void editArtist() {
    clear();
    drawBox(20, 3, 80, 18);
    gotoxy(25, 5);

    loadArtistsToHashTable();
    FILE* file = fopen(ARTISTFILE, "rb+");
    if (file == NULL) {
        printf("Error: Could not open file for updating.\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    Artist artist;
    printf("Current Artists:\n");
    int i = 0;
    int listY = 7;
    while (fread(&artist, sizeof(artist), 1, file) == 1) {
        if (strlen(artist.artistName) > 0) {
            gotoxy(25, listY + i);
            printf("- %s", artist.artistName);
            i++;
        }
    }
    rewind(file);

    gotoxy(25, listY + i + 1);
    printf("Enter the name of the artist to update: ");
    char currentName[50];
    if (scanf("%49s", currentName) != 1) {
        gotoxy(25, listY + i + 3);
        printf("Error: Failed to read artist name.\n");
        fclose(file);
        gotoxy(25, listY + i + 5);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    HashNode* node = searchHashTable(currentName);
    if (node == NULL) {
        gotoxy(25, listY + i + 3);
        printf("Artist not found.\n");
        gotoxy(25, listY + i + 5);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        fclose(file);
        return;
    }

    char newName[50];
    gotoxy(25, listY + i + 3);
    printf("Enter New Artist Name: ");
    if (scanf("%49s", newName) != 1) {
        gotoxy(25, listY + i + 5);
        printf("Error: Failed to read new artist name.\n");
        fclose(file);
        gotoxy(25, listY + i + 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    strcpy(node->artist.artistName, newName);

    int updated = 0;
    rewind(file);
    while (fread(&artist, sizeof(artist), 1, file) == 1) {
        if (strcmp(artist.artistName, currentName) == 0) {
            fseek(file, -(long)sizeof(artist), SEEK_CUR);
            fwrite(&node->artist, sizeof(artist), 1, file);
            updated = 1;
            gotoxy(25, listY + i + 5);
            printf("Artist updated successfully.\n");
            break;
        }
    }
    if (!updated) {
        gotoxy(25, listY + i + 5);
        printf("Artist not found in file for updating.\n");
    }

    fclose(file);
    gotoxy(25, listY + i + 7);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Deletes an artist from the system.
 *
 * Prompts the user to input an artist name, removes the artist from the hash
 * table, and clears their data in the artist file.
 */
void deleteArtist() {
    clear();
    drawBox(20, 3, 80, 18);
    gotoxy(25, 5);

    printf("Enter the name of the artist to delete: ");
    char deleteName[50];
    if (scanf("%49s", deleteName) != 1) {
        gotoxy(25, 7);
        printf("Error: Failed to read artist name.");
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    FILE* file = fopen(ARTISTFILE, "rb+");
    if (file == NULL) {
        gotoxy(25, 7);
        printf("Error: Could not open file for updating.");
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    HashNode* node = searchHashTable(deleteName);
    if (node == NULL) {
        gotoxy(25, 7);
        printf("Artist not found in hash table.");
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        fclose(file);
        return;
    }
    strcpy(node->artist.artistName, "");

    Artist artist;
    int deleted = 0;
    rewind(file);
    while (fread(&artist, sizeof(artist), 1, file) == 1) {
        if (strcmp(artist.artistName, deleteName) == 0) {
            strcpy(artist.artistName, "");
            fseek(file, -(long)sizeof(artist), SEEK_CUR);
            if (fwrite(&artist, sizeof(artist), 1, file) == 1) {
                gotoxy(25, 9);
                printf("Artist deleted successfully.");
                deleted = 1;
            }
            else {
                gotoxy(25, 9);
                printf("Error: Could not delete artist data.");
            }
            break;
        }
    }
    if (!deleted) {
        gotoxy(25, 9);
        printf("Artist not found in file for deletion.");
    }

    fclose(file);
    gotoxy(25, 11);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}