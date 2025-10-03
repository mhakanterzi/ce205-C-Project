/**
 * @file adminArtist.cpp
 * @brief Implements a hash table for managing music artists.
 *
 * This file includes functions to hash, insert, search, and load artists
 * into a hash table for efficient management.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/music.h"

 /**
  * @brief Hash table for storing artist information.
  *
  * The hash table is implemented as an array of linked lists (chaining method).
  */
HashNode* hashTable[TABLE_SIZE];

/**
 * @brief Generates a hash value for a given string.
 *
 * This function computes a hash value using a polynomial rolling hash algorithm.
 *
 * @param str The input string to hash.
 * @return The hash value within the range of the table size.
 */
unsigned int hash(char* str) {
    unsigned int hashValue = 0;
    while (*str) {
        hashValue = (hashValue * 31) + *str;
        str++;
    }
    return hashValue % TABLE_SIZE;
}

/**
 * @brief Inserts an artist into the hash table.
 *
 * Creates a new node for the artist and adds it to the appropriate bucket.
 * If a collision occurs, the new node is added to the front of the linked list.
 *
 * @param artist The artist to insert into the hash table.
 */
void insertHashTable(Artist artist) {
    unsigned int index = hash(artist.artistName);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    newNode->artist = artist;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

/**
 * @brief Searches for an artist in the hash table.
 *
 * Looks for an artist by name in the hash table using the hash function and
 * traversing the linked list at the computed bucket.
 *
 * @param artistName The name of the artist to search for.
 * @return Pointer to the found hash node containing the artist, or NULL if not found.
 */
HashNode* searchHashTable(char* artistName) {
    unsigned int index = hash(artistName);
    HashNode* current = hashTable[index];
    while (current != NULL) {
        if (strcmp(current->artist.artistName, artistName) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/**
 * @brief Loads artist data from a file into the hash table.
 *
 * Reads artist records from a binary file and inserts them into the hash table.
 * If the file does not exist, the function exits silently.
 */
void loadArtistsToHashTable() {
    FILE* file = fopen(ARTISTFILE, "rb");
    if (file == NULL) {
        // Exit silently if the file does not exist
        return;
    }

    Artist artist;
    while (fread(&artist, sizeof(artist), 1, file) == 1) {
        if (strlen(artist.artistName) > 0) {
            insertHashTable(artist);
        }
    }
    fclose(file);
}
