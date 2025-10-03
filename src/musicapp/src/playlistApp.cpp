/**
 * @file playlistApp.cpp
 * @brief Application-level playlist management functionalities.
 *
 * This file includes functions to create, edit, delete, and list playlists.
 * It utilizes hash table techniques for efficient playlist operations.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../music/header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

 /**
  * @brief Creates a new playlist.
  *
  * Prompts the user to input a playlist name and initializes a new playlist.
  * The playlist is added to the hash table and saved to the file.
  */
void createPlaylist() {
    HashTable* ht = getPlaylistHashTable();
    if (!ht) {
        printf("Error: Could not initialize playlistHashTable.\n");
        gotoxy(25, 5);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    clear();
    drawBox(20, 3, 80, 20);

    Playlist* pl = (Playlist*)malloc(sizeof(Playlist));
    if (!pl) {
        gotoxy(25, 5);
        printf("Error: Memory allocation failed!\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    memset(pl, 0, sizeof(Playlist));

    gotoxy(25, 5);
    printf("Enter playlist name: ");
    scanf("%49s", pl->playlistName);
    pl->songCount = 0;
    pl->isDeleted = 0;

    if (linearProbingInsert(pl)) {
        savePlaylistsToFile();
        gotoxy(25, 7);
        printf("Playlist '%s' created successfully!\n", pl->playlistName);
    }
    else {
        gotoxy(25, 7);
        printf("Error: Could not create playlist '%s'. It may already exist or the table is full.\n", pl->playlistName);
    }

    gotoxy(25, 9);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Edits an existing playlist.
 *
 * Allows the user to add or remove songs from a playlist. The playlist is identified
 * by its name, and changes are saved to the file.
 */
void editPlaylistMenuOption() {
    HashTable* ht = getPlaylistHashTable();
    if (!ht) {
        printf("Error: Could not initialize playlistHashTable.\n");
        gotoxy(25, 5);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    clear();
    drawBox(20, 3, 80, 20);

    int index = 0;
    gotoxy(25, 5);
    printf("Existing Playlists:\n");

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (ht->table[i] != NULL && !ht->table[i]->isDeleted) {
            gotoxy(25, 7 + index);
            printf("- %s", ht->table[i]->playlistName);
            index++;
        }
    }

    char target[50];
    gotoxy(25, 9 + index);
    printf("Enter the playlist name you want to edit: ");
    scanf("%49s", target);

    Playlist* pl = findPlaylist(target);
    if (!pl) {
        gotoxy(25, 11 + index);
        printf("Playlist not found.\n");
        gotoxy(25, 13 + index);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    gotoxy(25, 11 + index);
    printf("Add song (A) or Remove song (R)? ");
    char choice;
    scanf(" %c", &choice);

    if (choice == 'A' || choice == 'a') {
        if (pl->songCount >= MAX_SONGS_PER_PLAYLIST) {
            gotoxy(25, 13 + index);
            printf("Playlist is at max capacity!\n");
            gotoxy(25, 15 + index);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
        }
        else {
            char songName[50];
            gotoxy(25, 13 + index);
            printf("Enter song name to add: ");
            scanf("%49s", songName);

            strcpy(pl->songs[pl->songCount], songName);
            pl->songCount++;

            savePlaylistsToFile();

            gotoxy(25, 15 + index);
            printf("Song '%s' added to playlist '%s'.\n", songName, pl->playlistName);
            gotoxy(25, 17 + index);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
        }
    }
    else if (choice == 'R' || choice == 'r') {
        if (pl->songCount == 0) {
            gotoxy(25, 13 + index);
            printf("This playlist has no songs!\n");
            gotoxy(25, 15 + index);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
        }
        else {
            char songName[50];
            gotoxy(25, 13 + index);
            printf("Enter song name to remove: ");
            scanf("%49s", songName);

            int removeIndex = -1;
            for (int i = 0; i < pl->songCount; i++) {
                if (strcmp(pl->songs[i], songName) == 0) {
                    removeIndex = i;
                    break;
                }
            }
            if (removeIndex == -1) {
                gotoxy(25, 15 + index);
                printf("Song '%s' not found in the playlist.\n", songName);
                gotoxy(25, 17 + index);
                printf("Press Enter to continue...");
#ifdef _WIN32
                getch();
#else
                getchar();
#endif
            }
            else {
                for (int i = removeIndex; i < pl->songCount - 1; i++) {
                    strcpy(pl->songs[i], pl->songs[i + 1]);
                }
                pl->songCount--;

                savePlaylistsToFile();

                gotoxy(25, 15 + index);
                printf("Song '%s' removed from playlist '%s'.\n", songName, pl->playlistName);
                gotoxy(25, 17 + index);
                printf("Press Enter to continue...");
#ifdef _WIN32
                getch();
#else
                getchar();
#endif
            }
        }
    }
    else {
        gotoxy(25, 13 + index);
        printf("Invalid choice.\n");
        gotoxy(25, 15 + index);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }
}

/**
 * @brief Deletes a playlist.
 *
 * Prompts the user to input the name of a playlist to delete. The playlist is marked
 * as deleted in the hash table and the changes are saved to the file.
 */
void deletePlaylistOption() {
    HashTable* ht = getPlaylistHashTable();
    if (!ht) {
        printf("Error: Could not initialize playlistHashTable.\n");
        gotoxy(25, 5);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    clear();
    drawBox(20, 3, 80, 20);

    int index = 0;
    gotoxy(25, 5);
    printf("Existing Playlists:\n");

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (ht->table[i] != NULL && !ht->table[i]->isDeleted) {
            gotoxy(25, 7 + index);
            printf("- %s", ht->table[i]->playlistName);
            index++;
        }
    }

    char target[50];
    gotoxy(25, 9 + index);
    printf("Enter the playlist name you want to delete: ");
    scanf("%49s", target);

    if (quadraticProbingDelete(target)) {
        savePlaylistsToFile();
        gotoxy(25, 11 + index);
        printf("Playlist '%s' deleted successfully!\n", target);
    }
    else {
        gotoxy(25, 11 + index);
        printf("Playlist not found or could not be deleted.\n");
    }

    gotoxy(25, 13 + index);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Lists all playlists and their songs.
 *
 * Reads the playlist file and displays all playlists along with the songs
 * they contain.
 */
void listPlaylists() {
    clear();
    drawBox(20, 3, 80, 20);
    FILE* file = fopen(PLAYLISTFILE, "rb");
    if (!file) {
        gotoxy(25, 5);
        printf("Error: Could not open playlist file!\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    gotoxy(25, 5);
    printf("--- Playlist  ---");

    Playlist pl;
    int line = 7; 
    while (fread(&pl, sizeof(Playlist), 1, file) == 1) {
        if (!pl.isDeleted) {
            gotoxy(25, line);
            printf("Playlist Name: %s", pl.playlistName);
            line++;

            gotoxy(25, line);
            printf("Songs:");
            line++;
            for (int i = 0; i < pl.songCount; i++) {
                gotoxy(27, line); 
                printf("- %s", pl.songs[i]);
                line++;
            }
            line++; 
        }
    }
    fclose(file);

    gotoxy(25, line + 1);
    printf("--- Playlist Completed ---");

    gotoxy(25, line + 3);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

