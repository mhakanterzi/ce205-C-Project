#ifndef MUSIC_H
#define MUSIC_H

/**
 * @file music.h
 * @brief Header file for the Music Application.
 *
 * This file contains declarations of structures, macros, and function prototypes
 * used across the music application, including user management, playlists, songs,
 * artists, genres, albums, hashing mechanisms, and search functionalities.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../../musicapp/header/musicapp.h"

/*
 * @def ARTISTFILE
 * @brief Filename for storing artist information.
 */
#define ARTISTFILE   "Artist.bin"

/*
 * @def GENREFILE
 * @brief Filename for storing genre information.
 */
#define GENREFILE    "Genre.bin"

/*
 * @def SONGFILE
 * @brief Filename for storing song information.
 */
 #define SONGFILE     "Songs.bin"

/*
 * @def ALBUMFILE
 * @brief Filename for storing album information.
 */
#define ALBUMFILE    "Album.bin"

/*
 * @def PLAYLISTFILE
 * @brief Filename for storing playlist information.
 */
#define PLAYLISTFILE "Playlist.bin"

/*
 * @def USERFILE
 * @brief Filename for storing user information.
 */
#define USERFILE     "UserInfo.bin"

#ifdef _WIN32
/**
 * @brief Includes Windows-specific headers for console and file operations.
 */
#include <conio.h>
#include <windows.h>
#endif

/**
 * @struct User
 * @brief Structure representing a user in the application.
 *
 * Contains the username and the user's password.
 */
typedef struct {
    char userName[50];      /**< @brief The username of the user. */
    char userPassword[20];  /**< @brief The password of the user. */
} User;

/**
 * @def CHAR_RANGE 256
 * @struct HuffmanNode
 * @brief Structure representing a node in the Huffman tree.
 *
 * Contains a character, its frequency, and the corresponding Huffman code.
 */
#define CHAR_RANGE 256
typedef struct {
    unsigned char character; /**< @brief The character. */
    int frequency;           /**< @brief The frequency of the character. */
    char code[CHAR_RANGE];   /**< @brief The Huffman code for the character. */
} HuffmanNode;

/**
 * @struct HuffmanCode
 * @brief Structure representing the Huffman code for a character.
 *
 * Contains the character and its corresponding Huffman code.
 */
typedef struct {
    unsigned char character; /**< @brief The character. */
    char code[CHAR_RANGE];   /**< @brief The Huffman code for the character. */
} HuffmanCode;

/**
 * @struct MinHeapNode
 * @brief Structure representing a node in the Min Heap used for Huffman coding.
 *
 * Contains a character, its frequency, and pointers to its left and right children.
 */
typedef struct MinHeapNode {
    unsigned char character; /**< @brief The character. */
    int frequency;           /**< @brief The frequency of the character. */
    struct MinHeapNode* left;  /**< @brief Pointer to the left child node. */
    struct MinHeapNode* right; /**< @brief Pointer to the right child node. */
} MinHeapNode;

/**
 * @struct MinHeap
 * @brief Structure representing a Min Heap.
 *
 * Contains the current size, capacity, and an array of pointers to MinHeapNodes.
 */
typedef struct MinHeap {
    int size;             /**< @brief Current number of elements in the heap. */
    int capacity;         /**< @brief Maximum capacity of the heap. */
    MinHeapNode** array;  /**< @brief Array of pointers to MinHeapNodes. */
} MinHeap;

/* Function Prototypes for Huffman Coding */

/**
 * @brief Creates a new Huffman tree node.
 *
 * @param character The character to be stored in the node.
 * @param frequency The frequency of the character.
 * @return Pointer to the newly created MinHeapNode.
 */
MinHeapNode* createNode(unsigned char character, int frequency);

/**
 * @brief Creates a Min Heap with a given capacity.
 *
 * @param capacity The maximum capacity of the heap.
 * @return Pointer to the newly created MinHeap.
 */
MinHeap* createMinHeap(int capacity);

/**
 * @brief Swaps two MinHeapNode pointers.
 *
 * @param a Pointer to the first MinHeapNode pointer.
 * @param b Pointer to the second MinHeapNode pointer.
 */
void swapNodes(MinHeapNode** a, MinHeapNode** b);

/**
 * @brief Maintains the min heap property for a subtree rooted at a given index.
 *
 * @param heap Pointer to the MinHeap.
 * @param idx Index of the root of the subtree.
 */
void minHeapify(MinHeap* heap, int idx);

/**
 * @brief Extracts the node with the minimum frequency from the heap.
 *
 * @param heap Pointer to the MinHeap.
 * @return Pointer to the extracted MinHeapNode.
 */
MinHeapNode* extractMin(MinHeap* heap);

/**
 * @brief Inserts a new node into the Min Heap.
 *
 * @param heap Pointer to the MinHeap.
 * @param node Pointer to the MinHeapNode to be inserted.
 */
void insertMinHeap(MinHeap* heap, MinHeapNode* node);

/**
 * @brief Builds a Min Heap from an unordered array of nodes.
 *
 * @param heap Pointer to the MinHeap.
 */
void buildMinHeap(MinHeap* heap);

/**
 * @brief Builds a Huffman tree given characters and their frequencies.
 *
 * @param data Array of characters.
 * @param freq Array of frequencies corresponding to the characters.
 * @param size Number of characters.
 * @return Pointer to the root of the constructed Huffman tree.
 */
MinHeap* buildHuffmanTree(unsigned char* data, int* freq, int size);

/**
 * @brief Generates Huffman codes by traversing the Huffman tree.
 *
 * @param root Pointer to the root of the Huffman tree.
 * @param code Current Huffman code being built.
 * @param top Current index in the code array.
 * @param codes Array to store the generated Huffman codes.
 * @param index Pointer to the current index in the codes array.
 */
void generateCodes(MinHeapNode* root, char* code, int top, HuffmanCode* codes, int* index);

/**
 * @brief Builds a Huffman table from given characters and their frequencies.
 *
 * @param data Array of characters.
 * @param freq Array of frequencies corresponding to the characters.
 * @param size Number of characters.
 * @param codes Array to store the generated Huffman codes.
 * @param codeCount Pointer to store the number of generated codes.
 */
void buildHuffmanTable(unsigned char* data, int* freq, int size, HuffmanCode* codes, int* codeCount);

/**
 * @brief Encodes a given input string using the provided Huffman codes.
 *
 * @param input The string to be encoded.
 * @param codes Array of Huffman codes.
 * @param codeCount Number of Huffman codes.
 * @return Encoded string.
 */
char* huffmanEncode(char* input, HuffmanCode* codes, int codeCount);

/* Function Prototypes for User Management */

/**
 * @brief Saves a user's information to the user file.
 *
 * @param user Pointer to the User structure to be saved.
 * @return 1 if successful, otherwise 0.
 */
int saveUser(User* user);

/**
 * @brief Checks if a user's credentials are valid.
 *
 * @param username The username to be checked.
 * @param password The password to be checked.
 * @return 1 if credentials are valid, 0 if invalid, and -1 if the user file is not found.
 */
int checkUser(const char* username, char* password);

/**
 * @brief Authenticates an admin user.
 *
 * Function to handle admin authentication processes.
 */
void adminAuth();

/**
 * @brief Registers a new user.
 *
 * Function to handle user registration processes.
 */
void userRegister();

/**
 * @brief Logs in an existing user.
 *
 * Function to handle user login processes.
 */
void userLogin();

/* Function Prototypes for Artist Management */

/**
 * @def TABLE_SIZE 100
 * @struct Artist
 * @brief Structure representing an artist.
 *
 * Contains the name of the artist.
 */
#define TABLE_SIZE 100
typedef struct {
    char artistName[50]; /**< @brief The name of the artist. */
} Artist;

/**
 * @struct HashNode
 * @brief Structure representing a node in the artist hash table.
 *
 * Contains an Artist and a pointer to the next HashNode in case of collisions.
 */
typedef struct HashNode {
    Artist artist;               /**< @brief The artist data. */
    struct HashNode* next;       /**< @brief Pointer to the next node in the chain. */
} HashNode;

/**
 * @var hashTable
 * @brief Hash table array for storing artists.
 *
 * An array of pointers to HashNodes, used for storing and managing artists.
 */
extern HashNode* hashTable[TABLE_SIZE];

/**
 * @brief Computes the hash value for a given string.
 *
 * @param str The string to hash.
 * @return The hash value as an unsigned integer.
 */
unsigned int hash(char* str);

/**
 * @brief Inserts an artist into the hash table.
 *
 * @param artist The Artist structure to be inserted.
 */
void insertHashTable(Artist artist);

/**
 * @brief Searches for an artist in the hash table by name.
 *
 * @param artistName The name of the artist to search for.
 * @return Pointer to the found HashNode, or nullptr if not found.
 */
HashNode* searchHashTable(char* artistName);

/**
 * @brief Loads artists from the artist file into the hash table.
 *
 * Reads artist data from `ARTISTFILE` and inserts them into the in-memory hash table.
 */
void loadArtistsToHashTable();

/* Function Prototypes for Genre Management */

/**
 * @struct Genre
 * @brief Structure representing a music genre.
 *
 * Contains the name of the genre.
 */
typedef struct {
    char genreName[50]; /**< @brief The name of the genre. */
} Genre;

/**
 * @brief Heapifies a subtree rooted at index i.
 *
 * @param arr Array of Genre structures.
 * @param n Size of the heap.
 * @param i Index of the root of the subtree.
 */
void heapify(Genre* arr, int n, int i);

/**
 * @brief Sorts an array of genres using heap sort.
 *
 * @param arr Array of Genre structures.
 * @param n Number of genres in the array.
 */
void heapSort(Genre* arr, int n);

/**
 * @brief Sorts genres and saves them to a specified file.
 *
 * @param filename The name of the file to save the sorted genres.
 */
void sortAndSaveGenres(const char* filename);

/**
 * @brief Updates a genre's name in the genre file.
 *
 * @param fileName The name of the genre file.
 * @param updatedGenre The genre name to be updated.
 * @param newGenre The new genre name.
 */
void updateGenreInFile(const char* fileName, const char* updatedGenre, const char* newGenre);

/**
 * @brief Deletes a genre from the genre file.
 *
 * @param filename The name of the genre file.
 * @param deleteGenreName The name of the genre to be deleted.
 */
void deleteGenreFromFile(const char* filename, const char* deleteGenreName);

/* Function Prototypes for Song Management */

/**
 * @struct Songs
 * @brief Structure representing a song.
 *
 * Contains the song's name, artist, genre, play count, and pointers for a doubly linked list.
 */
typedef struct Songs {
    char songName[50];     /**< @brief The name of the song. */
    char artistName[50];   /**< @brief The name of the artist. */
    char genreName[50];    /**< @brief The genre of the song. */
    int playCount;         /**< @brief The number of times the song has been played. */
    struct Songs* next;    /**< @brief Pointer to the next song in the list. */
    struct Songs* prev;    /**< @brief Pointer to the previous song in the list. */
} Songs;

/**
 * @var head
 * @brief Pointer to the head of the songs linked list.
 */
extern Songs* head;

/**
 * @var tail
 * @brief Pointer to the tail of the songs linked list.
 */
extern Songs* tail;

/**
 * @brief Adds a song to the songs linked list.
 *
 * @param song The Songs structure to be added.
 */
void addSongToList(Songs song);

/**
 * @brief Loads songs from the songs file into the linked list.
 *
 * Reads song data from `SONGFILE` and populates the in-memory linked list.
 */
void loadSongs();

/**
 * @brief Saves the songs from the linked list to the songs file.
 *
 * Writes the song data from the in-memory linked list to `SONGFILE`.
 */
void saveSongs();

/**
 * @brief Clears the songs linked list from memory.
 *
 * Frees all nodes in the linked list and resets the head and tail pointers.
 */
void clearList();

/* Function Prototypes for Album Management */

/**
 * @struct Album
 * @brief Structure representing an album.
 *
 * Contains the album's name, a list of songs in the album, and the count of songs.
 */
#define MAX_SONGS_PER_ALBUM 100
typedef struct {
    char albumName[50];                           /**< @brief The name of the album. */
    char songList[MAX_SONGS_PER_ALBUM][50];       /**< @brief List of songs in the album. */
    int songCount;                                /**< @brief Number of songs in the album. */
} Album;

#define BP_ORDER 4 /**< @brief Order of the B+ Tree for albums. */

/**
 * @struct BPTreeNode
 * @brief Structure representing a node in the B+ Tree.
 *
 * Contains keys (album names), child pointers, the count of keys, and a flag indicating if it's a leaf node.
 */
typedef struct BPTreeNode {
    char keys[BP_ORDER][50];                      /**< @brief Album names stored in the node. */
    struct BPTreeNode* children[BP_ORDER + 1];    /**< @brief Pointers to child nodes. */
    int count;                                    /**< @brief Number of keys currently stored. */
    int isLeaf;                                   /**< @brief Flag indicating if the node is a leaf. */
} BPTreeNode;

/**
 * @var albumBPTreeRoot
 * @brief Pointer to the root of the B+ Tree for albums.
 */
extern BPTreeNode* albumBPTreeRoot;

/**
 * @brief Creates a new B+ Tree node.
 *
 * @return Pointer to the newly created BPTreeNode.
 */
BPTreeNode* createBPTreeNode();

/**
 * @brief Inserts an album into the B+ Tree.
 *
 * @param root Double pointer to the root of the B+ Tree.
 * @param albumName The name of the album to be inserted.
 */
void bptInsertAlbum(BPTreeNode** root, const char* albumName);

/**
 * @brief Searches for an album in the B+ Tree.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param albumName The name of the album to search for.
 * @return 1 if the album is found, 0 otherwise.
 */
int bptSearchAlbum(BPTreeNode* root, const char* albumName);

/**
 * @brief Deletes an album from the B+ Tree.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param albumName The name of the album to delete.
 * @return 1 if the album was successfully deleted, 0 otherwise.
 */
int bptDeleteAlbum(BPTreeNode* root, const char* albumName);

/**
 * @brief Prints the B+ Tree structure for albums.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param level Current level in the tree (used for formatting).
 */
void printBPTree(BPTreeNode* root, int level);

/**
 * @brief Adds a new album to the system.
 *
 * Function to handle the process of adding a new album.
 */
void addAlbum();

/**
 * @brief Updates an existing album's information.
 *
 * Function to handle updating details of an existing album.
 */
void updateAlbum();

/**
 * @brief Deletes an album from the system.
 *
 * Function to handle the deletion of an existing album.
 */
void deleteAlbum();

/* Function Prototypes for Playlist Management */

/**
 * @struct Playlist
 * @brief Structure representing a playlist.
 *
 * Contains the playlist's name, artist name, genre name, list of songs, song count,
 * and a flag indicating if the playlist is deleted.
 */
#define MAX_PLAYLIST_NAME 50
#define MAX_SONGS_PER_PLAYLIST 100
#define HASH_TABLE_SIZE 101 // Asal sayı tercih edilir

typedef struct Playlist {
    char playlistName[MAX_PLAYLIST_NAME];              /**< @brief The name of the playlist. */
    char artistName[50];                               /**< @brief The name of the artist associated with the playlist. */
    char genreName[50];                                /**< @brief The genre associated with the playlist. */
    char songs[MAX_SONGS_PER_PLAYLIST][50];           /**< @brief List of songs in the playlist. */
    int songCount;                                     /**< @brief Number of songs in the playlist. */
    int isDeleted;                                     /**< @brief Flag indicating if the playlist is deleted. */
} Playlist;

#define HASH_TABLE_SIZE 101 /**< @brief Size of the hash table for playlists. Primarily a prime number for better distribution. */

/**
 * @struct HashTable
 * @brief Structure representing a hash table for playlists.
 *
 * Contains an array of pointers to Playlists, used for storing and managing playlists.
 */
typedef struct HashTable {
    Playlist* table[HASH_TABLE_SIZE]; /**< @brief Array of pointers to Playlist structures. */
} HashTable;

/* Function Prototypes for Playlist Hash Table */

/**
 * @brief Computes the hash value for a given key (playlist name).
 *
 * @param key The playlist name to hash.
 * @return The hash value as an unsigned integer.
 */
unsigned int hashFunction(const char* key);

/**
 * @brief Creates and initializes a new hash table for playlists.
 *
 * @return Pointer to the newly created HashTable.
 */
HashTable* createHashTable();

/**
 * @brief Inserts a playlist into the hash table using linear probing.
 *
 * @param pl Pointer to the Playlist structure to be inserted.
 * @return 1 if insertion is successful, 0 if a duplicate is found.
 */
int linearProbingInsert(Playlist* pl);

/**
 * @brief Deletes a playlist from the hash table using quadratic probing.
 *
 * @param playlistName The name of the playlist to delete.
 * @return 1 if deletion is successful, 0 if the playlist is not found.
 */
int quadraticProbingDelete(const char* playlistName);

/**
 * @brief Finds a playlist in the hash table by name.
 *
 * @param playlistName The name of the playlist to find.
 * @return Pointer to the found Playlist, or nullptr if not found.
 */
Playlist* findPlaylist(const char* playlistName);

/**
 * @brief Edits a playlist's details in the hash table.
 *
 * @param playlistName The current name of the playlist to edit.
 * @param newPlaylistName The new name for the playlist.
 * @param newArtistName The new artist name for the playlist.
 * @param newGenreName The new genre name for the playlist.
 * @return 1 if edit is successful, 0 if the playlist is not found.
 */
int sparseMatrixEdit(const char* playlistName, const char* newPlaylistName, const char* newArtistName, const char* newGenreName);

/**
 * @brief Loads playlists from the playlist file into the hash table.
 *
 * Reads playlist data from `PLAYLISTFILE` and populates the in-memory hash table.
 */
void loadPlaylistsFromFile();

/**
 * @brief Saves playlists from the hash table to the playlist file.
 *
 * Writes playlist data from the in-memory hash table to `PLAYLISTFILE`.
 */
void savePlaylistsToFile();

/**
 * @brief Retrieves the singleton instance of the playlist hash table.
 *
 * @return Pointer to the HashTable used for playlists.
 */
HashTable* getPlaylistHashTable();

/* Function Prototypes for Search Structures */

/**
 * @struct Queue
 * @brief Structure representing a queue of songs.
 *
 * Implements a simple circular queue using an array to store Songs.
 */
#define MAX 100
typedef struct {
    Songs songs[MAX]; /**< @brief Array to store songs in the queue. */
    int front;        /**< @brief Index of the front element in the queue. */
    int rear;         /**< @brief Index of the rear element in the queue. */
} Queue;

/**
 * @brief Initializes a Queue structure.
 *
 * Sets the front and rear indices to indicate an empty queue.
 *
 * @param q Pointer to the Queue structure to initialize.
 */
void initQueue(Queue* q);

/**
 * @brief Checks if the queue is empty.
 *
 * @param q Pointer to the Queue structure.
 * @return true if the queue is empty, false otherwise.
 */
int isEmpty(Queue* q);

/**
 * @brief Checks if the queue is full.
 *
 * @param q Pointer to the Queue structure.
 * @return true if the queue is full, false otherwise.
 */
int isFull(Queue* q);

/**
 * @brief Enqueues a song into the queue.
 *
 * Adds a song to the rear of the queue if it's not full.
 *
 * @param q Pointer to the Queue structure.
 * @param song The Songs structure to enqueue.
 */
void enqueue(Queue* q, Songs song);

/**
 * @brief Dequeues a song from the queue.
 *
 * Removes and returns the song at the front of the queue if it's not empty.
 *
 * @param q Pointer to the Queue structure.
 * @return The Songs structure dequeued from the front of the queue.
 */
Songs dequeue(Queue* q);

/**
 * @struct PlaylistQueue
 * @brief Structure representing a queue of playlists.
 *
 * Implements a simple circular queue using an array to store Playlists.
 */
typedef struct {
    Playlist playlists[MAX]; /**< @brief Array to store playlists in the queue. */
    int front;               /**< @brief Index of the front element in the queue. */
    int rear;                /**< @brief Index of the rear element in the queue. */
} PlaylistQueue;

/**
 * @brief Initializes a PlaylistQueue structure.
 *
 * Sets the front and rear indices to indicate an empty playlist queue.
 *
 * @param q Pointer to the PlaylistQueue structure to initialize.
 */
void initPlaylistQueue(PlaylistQueue* q);

/**
 * @brief Checks if the playlist queue is empty.
 *
 * @param q Pointer to the PlaylistQueue structure.
 * @return true if the queue is empty, false otherwise.
 */
int isPlaylistQueueEmpty(PlaylistQueue* q);

/**
 * @brief Checks if the playlist queue is full.
 *
 * @param q Pointer to the PlaylistQueue structure.
 * @return true if the queue is full, false otherwise.
 */
int isPlaylistQueueFull(PlaylistQueue* q);

/**
 * @brief Enqueues a playlist into the playlist queue.
 *
 * Adds a playlist to the rear of the queue if it's not full.
 *
 * @param q Pointer to the PlaylistQueue structure.
 * @param playlist The Playlist structure to enqueue.
 */
void enqueuePlaylist(PlaylistQueue* q, Playlist playlist);

/**
 * @brief Dequeues a playlist from the playlist queue.
 *
 * Removes and returns the playlist at the front of the queue if it's not empty.
 *
 * @param q Pointer to the PlaylistQueue structure.
 * @return The Playlist structure dequeued from the front of the queue.
 */
Playlist dequeuePlaylist(PlaylistQueue* q);

/* Function Prototypes for Search Algorithms */

/**
 * @brief Computes the prefix table for the KMP search algorithm.
 *
 * @param pattern The pattern string.
 * @param lps Array to store the longest prefix suffix values.
 */
#define MAX_ALBUM_NAME_LEN 30
void computePrefixTable(char* pattern, int* lps);

/**
 * @brief Performs the Knuth-Morris-Pratt (KMP) search algorithm.
 *
 * Searches for the first occurrence of the pattern in the text.
 *
 * @param text The text string to search within.
 * @param pattern The pattern string to search for.
 * @return The index of the first occurrence of the pattern in the text, or -1 if not found.
 */
int KMPsearch(char* text, char* pattern);

/* Function Prototypes for Bucket Management */

/**
 * @struct Bucket
 * @brief Structure representing a bucket in the genre hash table.
 *
 * Contains an array of Genre structures and a count of genres in the bucket.
 */
#define BUCKET_SIZE 26 
typedef struct {
    Genre genres[100]; /**< @brief Array of genres in the bucket. */
    int count;         /**< @brief Number of genres currently in the bucket. */
} Bucket;

/**
 * @brief Initializes an array of buckets for genre management.
 *
 * Sets the initial count of genres in each bucket to zero.
 *
 * @param buckets Array of Bucket structures to initialize.
 */
void initBuckets(Bucket buckets[]);

/**
 * @brief Determines the bucket index for a given genre name.
 *
 * @param genreName The name of the genre.
 * @return The index of the bucket where the genre should be stored.
 */
int getBucketIndex(char* genreName);

/**
 * @brief Inserts a genre into the appropriate bucket.
 *
 * @param buckets Array of Bucket structures.
 * @param genre The Genre structure to insert.
 */
void insertGenre(Bucket buckets[], Genre genre);

/* Function Prototypes for Song Sorting and Filtering */

/**
 * @brief Sorts an array of songs based on play count in descending order.
 *
 * @param songArray Array of Songs structures.
 * @param count Number of songs in the array.
 * @return Pointer to the sorted array of Songs.
 */
Songs* sortSongs(Songs* songArray, int count);

/**
 * @brief Calculates the maximum number of probes due to duplicate songs.
 *
 * @param genreSongs Array of Songs structures within a genre.
 * @param genreCount Number of songs in the genre.
 * @return The maximum number of probes encountered.
 */
int calculateMaxProbes(Songs* genreSongs, int genreCount);

/**
 * @brief Filters songs by a specific genre.
 *
 * @param songArray Array of Songs structures.
 * @param count Number of songs in the array.
 * @param genre The genre to filter songs by.
 * @param genreCount Pointer to store the number of filtered songs.
 * @return Pointer to the array of filtered Songs.
 */
Songs* filterSongsByGenre(Songs* songArray, int count, const char* genre, int* genreCount);

#endif // MUSIC_H
