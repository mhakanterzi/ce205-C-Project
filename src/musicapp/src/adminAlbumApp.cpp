/**
 * @file adminAlbumApp.cpp
 * @brief Application-level album management functionalities.
 *
 * This file includes functions to add, update, and delete albums.
 * The functions interact with the file system and utilize the B+ Tree for
 * efficient album operations.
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
  * @brief Adds a new album and its songs.
  *
  * Prompts the user to input an album name and its songs. The album is added
  * to the B+ Tree and saved to the album file. Songs must already exist in the
  * songs file to be added to the album.
  */
void addAlbum() {
    clear();
    drawBox(20, 3, 80, 18);

    FILE* albumFile = fopen(ALBUMFILE, "ab+");
    if (!albumFile) {
        gotoxy(25, 5);
        printf("Error: Could not open album file.\n");
        gotoxy(25, 7);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }
    Album album;
    memset(&album, 0, sizeof(album));

    gotoxy(25, 5);
    printf("Enter Album Name: ");
    scanf("%49s", album.albumName);

    bptInsertAlbum(&albumBPTreeRoot, album.albumName);

    while (1) {
        char songName[50] = { 0 };
        gotoxy(25, 7);
        printf("Enter Song Name (or 'END' to finish): ");
        scanf("%49s", songName);

        gotoxy(25, 9);

        if (strcmp(songName, "END") == 0) {
            break;
        }
        FILE* songsFile = fopen(SONGFILE, "rb");
        if (!songsFile) {
            printf("Error: Could not open songs file.\n");
            gotoxy(25, 11);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
            fclose(albumFile);
            return;
        }
        Songs song;
        int found = 0;
        while (fread(&song, sizeof(Songs), 1, songsFile) == 1) {
            if (strcmp(song.songName, songName) == 0) {
                found = 1;
                break;
            }
        }
        fclose(songsFile);

        if (!found) {
            printf("Error: Song '%s' not found in %s.\n", songName, SONGFILE);
            gotoxy(25, 11);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
            continue;
        }
        if (album.songCount < MAX_SONGS_PER_ALBUM) {
            strcpy(album.songList[album.songCount], songName);
            album.songCount++;
            printf("Song '%s' added to album '%s'.\n", songName, album.albumName);
        }
        else {
            printf("Error: Maximum song limit for this album reached.\n");
            gotoxy(25, 11);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
            break;
        }
        gotoxy(25, 11);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }

    gotoxy(25, 9);
    if (fwrite(&album, sizeof(Album), 1, albumFile) != 1) {
        printf("Error: Could not write album data.\n");
    }
    else {
        printf("Album '%s' updated successfully.\n", album.albumName);
    }
    fclose(albumFile);

    gotoxy(25, 11);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Updates an existing album by adding or removing songs.
 *
 * Prompts the user to select an action (add or remove a song). The selected
 * song is then added to or removed from the album.
 */
void updateAlbum() {
    clear();
    drawBox(20, 3, 80, 18);

    char albumName[50];

    FILE* albumFile = fopen(ALBUMFILE, "rb+");
    if (!albumFile) {
        gotoxy(25, 5);
        printf("Error: Could not open album file.\n");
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
    printf("Enter Album Name to Update: ");
    scanf("%49s", albumName);

    if (!bptSearchAlbum(albumBPTreeRoot, albumName)) {
        gotoxy(25, 7);
        printf("Error: Album '%s' not found in B+ Tree.\n", albumName);
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        fclose(albumFile);
        return;
    }

    Album album;
    long pos = 0;
    int found = 0;
    while (fread(&album, sizeof(Album), 1, albumFile) == 1) {
        if (strcmp(album.albumName, albumName) == 0) {
            found = 1;
            pos = ftell(albumFile) - sizeof(Album);
            break;
        }
    }
    if (!found) {
        gotoxy(25, 7);
        printf("Error: Album '%s' not found in file.\n", albumName);
        fclose(albumFile);
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    gotoxy(25, 7);
    printf("Do you want to add a song (A) or remove a song (R)? ");
    char action;
    scanf(" %c", &action);

    if (action == 'A' || action == 'a') {
        gotoxy(25, 9);
        printf("Enter Song Name to Add: ");
        char songName[50];
        scanf("%49s", songName);

        FILE* songsFile = fopen(SONGFILE, "rb");
        if (!songsFile) {
            gotoxy(25, 11);
            printf("Error: Could not open songs file.\n");
            fclose(albumFile);
            gotoxy(25, 13);
            printf("Press Enter to continue...");
#ifdef _WIN32
            getch();
#else
            getchar();
#endif
            return;
        }
        Songs song;
        int foundSong = 0;
        while (fread(&song, sizeof(Songs), 1, songsFile) == 1) {
            if (strcmp(song.songName, songName) == 0) {
                foundSong = 1;
                break;
            }
        }
        fclose(songsFile);

        gotoxy(25, 11);
        if (!foundSong) {
            printf("Error: Song '%s' not found in %s.\n", songName, SONGFILE);
        }
        else if (album.songCount < MAX_SONGS_PER_ALBUM) {
            strcpy(album.songList[album.songCount], songName);
            album.songCount++;
            printf("Song '%s' added to album '%s'.\n", songName, album.albumName);

            fseek(albumFile, pos, SEEK_SET);
            fwrite(&album, sizeof(Album), 1, albumFile);
        }
        else {
            printf("Error: Album song limit reached.\n");
        }
        gotoxy(25, 13);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }
    else if (action == 'R' || action == 'r') {
        gotoxy(25, 9);
        printf("Enter Song Name to Remove: ");
        char songName[50];
        scanf("%49s", songName);

        int foundSongIndex = -1;
        for (int i = 0; i < album.songCount; i++) {
            if (strcmp(album.songList[i], songName) == 0) {
                foundSongIndex = i;
                break;
            }
        }
        gotoxy(25, 11);
        if (foundSongIndex != -1) {
            for (int i = foundSongIndex; i < album.songCount - 1; i++) {
                strcpy(album.songList[i], album.songList[i + 1]);
            }
            album.songCount--;
            printf("Song '%s' removed from album '%s'.\n", songName, album.albumName);

            fseek(albumFile, pos, SEEK_SET);
            fwrite(&album, sizeof(Album), 1, albumFile);
        }
        else {
            printf("Error: Song '%s' not found in the album.\n", songName);
        }
        gotoxy(25, 13);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
    }
    fclose(albumFile);
}

/**
 * @brief Deletes an album by name.
 *
 * Removes the specified album from the album file and updates the B+ Tree.
 */
void deleteAlbum() {
    clear();
    drawBox(20, 3, 80, 18);

    gotoxy(25, 5);
    printf("Enter Album Name to Delete: ");
    char albumName[50];
    scanf("%49s", albumName);

    FILE* albumFile = fopen(ALBUMFILE, "rb+");
    if (!albumFile) {
        gotoxy(25, 7);
        printf("Error: Could not open album file.\n");
        gotoxy(25, 9);
        printf("Press Enter to continue...");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    if (!bptDeleteAlbum(albumBPTreeRoot, albumName)) {
        gotoxy(25, 7);
        printf("Warning: Album '%s' not found in B+ Tree or already removed.\n", albumName);
    }

    Album album;
    long position = 0;
    int found = 0;
    while (fread(&album, sizeof(Album), 1, albumFile) == 1) {
        if (strcmp(album.albumName, albumName) == 0) {
            found = 1;
            break;
        }
        position += sizeof(Album);
    }
    gotoxy(25, 9);
    if (!found) {
        printf("Error: Album '%s' not found.\n", albumName);
    }
    else {
        fseek(albumFile, position, SEEK_SET);
        Album emptyAlbum = { 0 };
        fwrite(&emptyAlbum, sizeof(Album), 1, albumFile);
        printf("Album '%s' deleted successfully.\n", albumName);
    }
    fclose(albumFile);

    gotoxy(25, 11);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}