/**
 * @file searchApp.cpp
 * @brief Provides search functionalities for songs, artists, albums, and genres.
 *
 * This file includes functions to search and interact with various music-related
 * data based on user input.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../music/header/music.h"
#include "../header/musicapp.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

 /**
  * @brief Searches for songs by name and allows the user to play a selected song.
  *
  * Prompts the user to input a search string, then displays all matching songs.
  * Users can choose to play a song, which increments its play count.
  */
void searchMusic() {
    clear();
    drawBox(20, 3, 80, 20);

    FILE* songsfile = fopen(SONGFILE, "rb+");
    if (!songsfile) {
        gotoxy(25, 6);
        printf("No songs file found!\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Songs songs;
    char searchStr[30];
    Queue searchQueue;
    initQueue(&searchQueue);

    gotoxy(25, 5);
    printf("What do you want to listen today? (min 3 chars)");

    int yPrompt = 7;
    do {
        gotoxy(25, yPrompt);
        printf("Search: ");
        scanf("%s", searchStr);
        if (strlen(searchStr) < 3) {
            gotoxy(25, yPrompt + 1);
            printf("Please enter at least 3 characters.");
        }
    } while (strlen(searchStr) < 3);

    rewind(songsfile);
    int found = 0;
    while (fread(&songs, sizeof(songs), 1, songsfile) == 1) {
        if (strstr(songs.songName, searchStr) != NULL) {
            enqueue(&searchQueue, songs);
            found = 1;
        }
    }

    if (found) {
        gotoxy(25, yPrompt + 3);
        printf("Found songs:");
        int line = yPrompt + 4; 

        Queue tempQueue = searchQueue;
        int index = 1;
        while (!isEmpty(&tempQueue)) {
            gotoxy(25, line);
            Songs foundSong = dequeue(&tempQueue);
            printf("%d) %s by %s", index, foundSong.songName, foundSong.artistName);
            index++;
            line++;
        }

        gotoxy(25, line + 1);
        printf("Select a song number to play (0 to cancel): ");
        int choice;
        scanf("%d", &choice);

        if (choice > 0 && choice < index) {
            rewind(songsfile);
            int currentIndex = 1;
            while (fread(&songs, sizeof(songs), 1, songsfile) == 1) {
                if (strstr(songs.songName, searchStr) != NULL) {
                    if (currentIndex == choice) {
                        songs.playCount += 1;
                        fseek(songsfile, -(long)sizeof(Songs), SEEK_CUR);
                        fwrite(&songs, sizeof(Songs), 1, songsfile);
                        gotoxy(25, line + 2);
                        printf("Now playing: %s by %s\n", songs.songName, songs.artistName);
                        break;
                    }
                    currentIndex++;
                }
            }
        }
        else if (choice != 0) {
            gotoxy(25, line + 2);
            printf("Invalid choice.");
        }
    }
    else {
        gotoxy(25, yPrompt + 3);
        printf("No songs found.");
    }

    fclose(songsfile);
    gotoxy(25, 23);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Searches for artists by name and displays all matches.
 *
 * Prompts the user to input a search string, then displays all matching artists.
 */
void searchArtist() {
    clear();
    drawBox(20, 3, 80, 20);

    FILE* artistFile = fopen(ARTISTFILE, "rb");
    if (!artistFile) {
        gotoxy(25, 6);
        printf("No artist file found!\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Artist artist;
    char searchStr[30];

    gotoxy(25, 5);
    printf("Which artist's songs to find? (min 3 chars)");
    int yPrompt = 7;
    do {
        gotoxy(25, yPrompt);
        printf("Search: ");
        scanf("%s", searchStr);
        if (strlen(searchStr) < 3) {
            gotoxy(25, yPrompt + 1);
            printf("Please enter at least 3 characters.");
        }
    } while (strlen(searchStr) < 3);

    int found = 0;
    int line = yPrompt + 3; 
    while (fread(&artist, sizeof(artist), 1, artistFile) == 1) {
        if (strstr(artist.artistName, searchStr) != NULL) {
            gotoxy(25, line); 
            printf("Found: %s", artist.artistName);
            line++; 
            found = 1;
        }
    }
    fclose(artistFile);

    if (!found) {
        gotoxy(25, yPrompt + 3);
        printf("No artist found.");
    }

    gotoxy(25, line + 2);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Searches for albums by name and displays matching results along with their songs.
 *
 * Prompts the user to input a search string, then displays all matching albums and their songs.
 */
void searchAlbum() {
    clear();
    drawBox(20, 3, 80, 20);

    FILE* albumFile = fopen(ALBUMFILE, "rb");
    if (!albumFile) {
        gotoxy(25, 6);
        printf("No album file found!\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Album album;
    char searchStr[MAX_ALBUM_NAME_LEN];

    gotoxy(25, 5);
    printf("Which album do you want to search for? (min 3 chars)");
    int yPrompt = 7;
    do {
        gotoxy(25, yPrompt);
        printf("Search: ");
        scanf("%s", searchStr);
        if (strlen(searchStr) < 3) {
            gotoxy(25, yPrompt + 1);
            printf("Please enter at least 3 characters.");
        }
    } while (strlen(searchStr) < 3);

    int foundAlbum = 0;
    int line = yPrompt + 3;
    while (fread(&album, sizeof(Album), 1, albumFile) == 1) {
        if (strstr(album.albumName, searchStr) != NULL) {
            foundAlbum = 1;
            gotoxy(25, line++);
            printf("Album: %s", album.albumName);
            gotoxy(25, line++);
            printf("Songs in this album:");
            for (int i = 0; i < album.songCount; i++) {
                gotoxy(27, line++);
                printf("- %s", album.songList[i]);
            }
            line++;
        }
    }
    if (!foundAlbum) {
        gotoxy(25, yPrompt + 3);
        printf("No albums found with given name.");
    }
    fclose(albumFile);

    gotoxy(25, line + 1);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}

/**
 * @brief Searches for genres by name and displays matching results.
 *
 * Prompts the user to input a search string, then displays all matching genres.
 */
void searchGenre() {
    clear();
    drawBox(20, 3, 80, 20);

    FILE* genreFile = fopen(GENREFILE, "rb");
    if (!genreFile) {
        gotoxy(25, 6);
        printf("No genre file found!\n");
#ifdef _WIN32
        getch();
#else
        getchar();
#endif
        return;
    }

    Genre genre;
    Bucket buckets[BUCKET_SIZE];
    initBuckets(buckets);

    char searchStr[30];
    gotoxy(25, 5);
    printf("Which genre do you want to search for? (min 3 chars)");
    int yPrompt = 7;
    do {
        gotoxy(25, yPrompt);
        printf("Search: ");
        scanf("%s", searchStr);
        if (strlen(searchStr) < 3) {
            gotoxy(25, yPrompt + 1);
            printf("Please enter at least 3 characters.");
        }
    } while (strlen(searchStr) < 3);

    while (fread(&genre, sizeof(Genre), 1, genreFile) == 1) {
        insertGenre(buckets, genre);
    }
    fclose(genreFile);

    int index = getBucketIndex(searchStr);
    int found = 0;
    if (index >= 0 && index < BUCKET_SIZE) {
        for (int i = 0; i < buckets[index].count; i++) {
            if (strstr(buckets[index].genres[i].genreName, searchStr) != NULL) {
                gotoxy(25, yPrompt + 3 + i);
                printf("Found: %s", buckets[index].genres[i].genreName);
                found = 1;
            }
        }
    }

    if (!found) {
        gotoxy(25, yPrompt + 3);
        printf("No genres found matching: %s", searchStr);
    }

    gotoxy(25, yPrompt + 5 + buckets[index].count);
    printf("Press Enter to continue...");
#ifdef _WIN32
    getch();
#else
    getchar();
#endif
}
