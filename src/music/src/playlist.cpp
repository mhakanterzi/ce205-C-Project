/**
 * @file playlist.cpp
 * @brief  playlist management functionalities.
 *
 * This file includes functions to create, edit, delete, and list playlists.
 * It utilizes hash table techniques for efficient playlist operations.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

/**
 * @brief Hash table for managing playlists.
 *
 * This hash table is utilized to store and manage playlists efficiently, enabling quick
 * access, insertion, and deletion of playlists based on their names or unique identifiers.
 */
static HashTable* playlistHashTable = NULL;

/**
 * @brief Frees memory and saves the current playlists to a file upon program exit.
 */
static void cleanup() {
    if (playlistHashTable) {
        savePlaylistsToFile();
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            if (playlistHashTable->table[i] != NULL) {
                free(playlistHashTable->table[i]);
            }
        }
        free(playlistHashTable);
        playlistHashTable = NULL;
    }
}

/**
 * @brief Hash function to generate an index based on a string key.
 * @param key The input string.
 * @return The computed hash index.
 */
unsigned int hashFunction(const char* key) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash * 31) + (*key++);
    }
    return hash % HASH_TABLE_SIZE;
}

/**
 * @brief Creates a hash table and initializes its values.
 * @return Pointer to the created hash table.
 */
HashTable* createHashTable() {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    if (!ht) {
        perror("Failed to create HashTable");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ht->table[i] = NULL;
    }
    return ht;
}

/**
 * @brief Gets the singleton instance of the playlist hash table.
 *        Initializes it if it does not exist.
 * @return Pointer to the playlist hash table.
 */
HashTable* getPlaylistHashTable() {
    if (playlistHashTable == NULL) {
        playlistHashTable = createHashTable();
        loadPlaylistsFromFile();
        atexit(cleanup);
    }
    return playlistHashTable;
}

/**
 * @brief Inserts a playlist into the hash table using linear probing.
 * @param pl The playlist to be inserted.
 * @return 1 if insertion is successful, 0 otherwise.
 */
int linearProbingInsert(Playlist* pl) {
    if (!playlistHashTable) {
        printf("Error: HashTable is not initialized.\n");
        return 0;
    }

    unsigned int index = hashFunction(pl->playlistName);
    unsigned int originalIndex = index;
    while (playlistHashTable->table[index] != NULL && !playlistHashTable->table[index]->isDeleted) {
        if (strcmp(playlistHashTable->table[index]->playlistName, pl->playlistName) == 0) {
            return 0;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
        if (index == originalIndex) {
            return 0;
        }
    }
    playlistHashTable->table[index] = pl;
    return 1;
}

/**
 * @brief Deletes a playlist from the hash table using quadratic probing.
 * @param playlistName The name of the playlist to be deleted.
 * @return 1 if deletion is successful, 0 otherwise.
 */
int quadraticProbingDelete(const char* playlistName) {
    if (!playlistHashTable) {
        printf("Error: HashTable is not initialized.\n");
        return 0;
    }

    unsigned int index = hashFunction(playlistName);
    unsigned int originalIndex = index;
    int i = 1;
    while (playlistHashTable->table[index] != NULL) {
        if (strcmp(playlistHashTable->table[index]->playlistName, playlistName) == 0 && !playlistHashTable->table[index]->isDeleted) {
            playlistHashTable->table[index]->isDeleted = 1;
            return 1;
        }
        index = (originalIndex + i * i) % HASH_TABLE_SIZE;
        i++;
        if (index == originalIndex) {
            break;
        }
    }
    return 0;
}

/**
 * @brief Finds a playlist by its name in the hash table.
 * @param playlistName The name of the playlist to find.
 * @return Pointer to the found playlist or NULL if not found.
 */
Playlist* findPlaylist(const char* playlistName) {
    if (!playlistHashTable) {
        printf("Error: HashTable is not initialized.\n");
        return NULL;
    }

    unsigned int index = hashFunction(playlistName);
    unsigned int originalIndex = index;
    int i = 1;
    while (playlistHashTable->table[index] != NULL) {
        if (strcmp(playlistHashTable->table[index]->playlistName, playlistName) == 0 && !playlistHashTable->table[index]->isDeleted) {
            return playlistHashTable->table[index];
        }
        index = (originalIndex + i * i) % HASH_TABLE_SIZE;
        i++;
        if (index == originalIndex) {
            break;
        }
    }
    return NULL;
}

/**
 * @brief Edits a playlist's details in a sparse matrix.
 * @param playlistName The name of the playlist to edit.
 * @param newPlaylistName The new name for the playlist.
 * @param newArtistName The new artist name.
 * @param newGenreName The new genre name.
 * @return 1 if edit is successful, 0 otherwise.
 */
int sparseMatrixEdit(const char* playlistName, const char* newPlaylistName, const char* newArtistName, const char* newGenreName) {
    Playlist* pl = findPlaylist(playlistName);
    if (!pl || pl->isDeleted) {
        return 0;
    }
    strcpy(pl->playlistName, newPlaylistName);
    strcpy(pl->artistName, newArtistName);
    strcpy(pl->genreName, newGenreName);
    return 1;
}

/**
 * @brief Loads playlists from a binary file into the hash table.
 */
void loadPlaylistsFromFile() {
    if (!playlistHashTable) {
        printf("Error: HashTable is not initialized.\n");
        return;
    }

    FILE* file = fopen(PLAYLISTFILE, "rb");
    if (!file) {
        perror("Failed to open playlist file");
        return;
    }
    Playlist pl;
    while (fread(&pl, sizeof(Playlist), 1, file) == 1) {
        if (!pl.isDeleted) {
            Playlist* newPl = (Playlist*)malloc(sizeof(Playlist));
            if (!newPl) {
                perror("Memory allocation failed for playlist");
                fclose(file);
                return;
            }
            memcpy(newPl, &pl, sizeof(Playlist));
            linearProbingInsert(newPl);
        }
    }
    fclose(file);
}

/**
 * @brief Saves playlists from the hash table to a binary file.
 */
void savePlaylistsToFile() {
    if (!playlistHashTable) {
        printf("Error: HashTable is not initialized.\n");
        return;
    }

    FILE* file = fopen(PLAYLISTFILE, "wb");
    if (!file) {
        perror("Failed to create playlist file");
        return;
    }
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (playlistHashTable->table[i] != NULL && !playlistHashTable->table[i]->isDeleted) {
            fwrite(playlistHashTable->table[i], sizeof(Playlist), 1, file);
        }
    }
    fclose(file);
}

/**
 * @brief Initializes a playlist queue.
 * @param q Pointer to the playlist queue to initialize.
 */
void initPlaylistQueue(PlaylistQueue* q) {
    q->front = q->rear = -1;
}

/**
 * @brief Checks if the playlist queue is empty.
 * @param q Pointer to the playlist queue.
 * @return 1 if the queue is empty, 0 otherwise.
 */
int isPlaylistQueueEmpty(PlaylistQueue* q) {
    return q->front == -1;
}

/**
 * @brief Checks if the playlist queue is full.
 * @param q Pointer to the playlist queue.
 * @return 1 if the queue is full, 0 otherwise.
 */
int isPlaylistQueueFull(PlaylistQueue* q) {
    return q->rear == MAX - 1;
}

/**
 * @brief Adds a playlist to the queue.
 * @param q Pointer to the playlist queue.
 * @param playlist The playlist to add.
 */
void enqueuePlaylist(PlaylistQueue* q, Playlist playlist) {
    if (isPlaylistQueueFull(q)) {
        printf("Queue is full!\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    q->playlists[q->rear] = playlist;
}

/**
 * @brief Removes a playlist from the queue.
 * @param q Pointer to the playlist queue.
 * @return The removed playlist.
 */
Playlist dequeuePlaylist(PlaylistQueue* q) {
    Playlist playlist = { };
    memset(&playlist, 0, sizeof(Playlist));
    if (isPlaylistQueueEmpty(q)) {
        printf("Queue is empty!\n");
        return playlist;
    }
    playlist = q->playlists[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }
    else {
        q->front++;
    }
    return playlist;
}
