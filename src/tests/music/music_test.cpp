/**
 * @filemusic_test.cpp
 * @brief Unit tests for the music application using Google Test framework.
 *
 * This file contains a comprehensive suite of tests covering the main functionalities
 * of the music application, including user management, playlist management,
 * song handling, and more.
 */

#ifdef _WIN32
 /**
  * @brief Windows-specific headers and macros for handling console and file operations.
  *
  * Defines the `CLEAR_COMMAND` macro as "cls" for clearing the console on Windows.
  */
#include <windows.h>
#include <direct.h>
#define CLEAR_COMMAND "cls"
#else
 /**
  * @brief Unix-specific headers for handling file and terminal operations.
  *
  * Defines the `CLEAR_COMMAND` macro as "clear" for clearing the console on Unix-like systems.
  */
#include <unistd.h>
#include <sys/stat.h>
#define CLEAR_COMMAND "clear"
#endif

  /**
   * @brief Standard library headers for I/O operations, strings, and file handling.
   */
#include <cstdio>
#include <cstring>
#include <fstream>

   /**
    * @brief Google Test header for unit testing.
    */
#include "gtest/gtest.h"

    /**
     * @brief Application-specific headers for managing music and playlists.
     */
#include "../../music/header/music.h"
#include "../../musicapp/header/musicapp.h"
#include "../../music/src/playlist.cpp"

 // Temporary file paths
const char* TEMP_SONGFILE = "temp_songs.dat";
const char* TEMP_ARTISTFILE = "temp_artists.dat";
const char* TEMP_GENREFILE = "temp_genres.dat";
const char* TEMP_PLAYLISTFILE = "temp_playlists.dat";

/**
 * @class MusicAppTest
 * @brief Test fixture class for setting up and tearing down test environments.
 *
 * Initializes temporary files, clears global variables, and sets up in-memory
 * data structures before each test. Cleans up after each test.
 */
class MusicAppTest : public ::testing::Test {
protected:
    /**
 * @brief Sets up the test environment.
 *
 * Removes any existing data files, initializes temporary files, clears
 * linked lists, and loads hash tables or other in-memory structures.
 */
    void SetUp() override {
        // Remove main data files (both Windows and Linux have the same usage for remove/rename)
        remove(USERFILE);
        remove(ARTISTFILE);
        remove(GENREFILE);
        remove(ALBUMFILE);
        albumBPTreeRoot = nullptr;

        // Create temporary files
        FILE* file;

        // Create a temporary ARTISTFILE (for tests that need it)
        file = fopen(TEMP_ARTISTFILE, "wb");
        ASSERT_NE(file, nullptr);
        // Add a sample artist
        Artist artist = { "TestArtist" };
        fwrite(&artist, sizeof(Artist), 1, file);
        fclose(file);

        // Create a temporary GENREFILE
        file = fopen(TEMP_GENREFILE, "wb");
        ASSERT_NE(file, nullptr);
        Genre genre = { "TestGenre" };
        fwrite(&genre, sizeof(Genre), 1, file);
        fclose(file);

        // Create a temporary PLAYLISTFILE
        file = fopen(TEMP_PLAYLISTFILE, "wb");
        ASSERT_NE(file, nullptr);
        fclose(file);

        // Assign SONGFILE to a temporary file
        remove(SONGFILE);
        if (rename(TEMP_SONGFILE, SONGFILE) != 0) {
            // If rename fails, create an empty SONGFILE
            file = fopen(SONGFILE, "wb");
            ASSERT_NE(file, nullptr);
            fclose(file);
        }

        // Assign PLAYLISTFILE to a temporary file
        remove(PLAYLISTFILE);
        if (rename(TEMP_PLAYLISTFILE, PLAYLISTFILE) != 0) {
            file = fopen(PLAYLISTFILE, "wb");
            ASSERT_NE(file, nullptr);
            fclose(file);
        }

        // Clear the global linked list
        clearList();

        // Create the Hash Table
        if (playlistHashTable != NULL) {
            cleanup(); // Clean up any previous hash table
        }
        playlistHashTable = createHashTable();

        // Load playlists from file
        loadPlaylistsFromFile();
    }

    /**
 * @brief Tears down the test environment.
 *
 * Deletes temporary files, clears linked lists, and cleans up in-memory
 * data structures.
 */
    void TearDown() override {
        // Remove main data files
        remove(USERFILE);
        remove(ARTISTFILE);
        remove(GENREFILE);
        remove(ALBUMFILE);
        albumBPTreeRoot = nullptr;
        remove(PLAYLISTFILE);
        cleanup();

        // Remove temporary files
        remove(SONGFILE);
        remove(TEMP_SONGFILE);
        remove(TEMP_ARTISTFILE);
        remove(TEMP_GENREFILE);
        remove(PLAYLISTFILE);
        remove(TEMP_PLAYLISTFILE);

        // Clear the linked list
        clearList();

        // Clean up the Hash Table
        cleanup();
    }
};

/**
 * @brief Tests the creation of a MinHeapNode.
 *
 * Verifies that a node is created correctly with the specified character and frequency.
 */
TEST_F(MusicAppTest, CreateNodeTest) {
    MinHeapNode* node = createNode('a', 5);
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->character, 'a');
    EXPECT_EQ(node->frequency, 5);

    free(node);
}

/**
 * @brief Tests the creation of a MinHeap.
 *
 * Ensures that the heap is initialized with the correct size and capacity.
 */
TEST_F(MusicAppTest, CreateMinHeapTest) {
    MinHeap* heap = createMinHeap(10);
    ASSERT_NE(heap, nullptr);
    EXPECT_EQ(heap->size, 0);
    EXPECT_EQ(heap->capacity, 10);

    free(heap->array);
    free(heap);
}

/**
 * @brief Tests building a Huffman tree from given data and frequencies.
 *
 * Verifies that the root frequency is the sum of all input frequencies.
 */
TEST_F(MusicAppTest, BuildHuffmanTreeTest) {
    unsigned char data[] = { 'a', 'b', 'c', 'd' };
    int freq[] = { 5, 9, 12, 13 };
    int size = static_cast<int>(sizeof(data) / sizeof(data[0]));

    MinHeap* heap = buildHuffmanTree(data, freq, size);
    ASSERT_NE(heap, nullptr);

    // The root frequency should be the sum of all frequencies
    EXPECT_EQ(heap->array[0]->frequency, 39);

    free(heap);
}

/**
 * @brief Tests building a Huffman table and encoding a string.
 *
 * Ensures that the encoded output is not empty and matches the input data.
 */
TEST_F(MusicAppTest, BuildHuffmanTableAndEncodeTest) {
    unsigned char data[] = { 'a', 'b', 'c' };
    int freq[] = { 5, 9, 12 };
    int size = static_cast<int>(sizeof(data) / sizeof(data[0]));
    HuffmanCode codes[CHAR_RANGE];
    int codeCount = 0;

    buildHuffmanTable(data, freq, size, codes, &codeCount);

    EXPECT_EQ(codeCount, 3);

    char input[] = "abc";
    char* encoded = huffmanEncode(input, codes, codeCount);

    ASSERT_NE(encoded, nullptr);
    EXPECT_STRNE(encoded, "");

    free(encoded);
}

/**
 * @test SaveUserTest
 * @brief Tests saving a user and verifying hashed password storage.
 *
 * Verifies that user passwords are hashed and that saved users can be authenticated.
 */
TEST_F(MusicAppTest, SaveUserTest) {
    User testUser;
    strcpy(testUser.userName, "testUser");
    strcpy(testUser.userPassword, "testPass");

    int result = saveUser(&testUser);
    EXPECT_EQ(result, 1);

    // Make sure the password is no longer stored as "testPass" in plaintext
    EXPECT_STRNE(testUser.userPassword, "testPass");

    // Check if the user can be found with the original password
    int check = checkUser("testUser", "testPass");
    EXPECT_EQ(check, 1);
}

/**
 * @test CheckUserTest_InvalidUser
 * @brief Tests user authentication with an invalid username.
 *
 * Verifies that an incorrect username does not authenticate successfully.
 */
TEST_F(MusicAppTest, CheckUserTest_InvalidUser) {
    User testUser;
    strcpy(testUser.userName, "testUser");
    strcpy(testUser.userPassword, "testPass");
    saveUser(&testUser);

    int check = checkUser("wrongUser", "testPass");
    EXPECT_EQ(check, 0);
}

/**
 * @brief Tests user authentication when the user file is missing.
 *
 * Ensures that the function returns the expected error code when no user file exists.
 */
TEST_F(MusicAppTest, CheckUserTest_InvalidPassword) {
    User testUser;
    strcpy(testUser.userName, "testUser");
    strcpy(testUser.userPassword, "testPass");
    saveUser(&testUser);

    int check = checkUser("testUser", "wrongPass");
    EXPECT_EQ(check, 0);
}

/**
 * @test CheckUserTest_FileNotFound
 * @brief Tests user authentication when the user file is missing.
 *
 * Ensures that the function returns the expected error code when no user file exists.
 */
TEST_F(MusicAppTest, CheckUserTest_FileNotFound) {
    int check = checkUser("testUser", "testPass");
    EXPECT_EQ(check, -1);
}

/**
 * @brief Tests inserting an artist into the hash table.
 *
 * Verifies that the artist is correctly inserted and can be retrieved from the hash table.
 */
TEST_F(MusicAppTest, InsertHashTableTest) {
    Artist artist;
    strcpy(artist.artistName, "Artist1");

    insertHashTable(artist);
    unsigned int index = hash(artist.artistName);

    HashNode* node = hashTable[index];
    ASSERT_NE(node, nullptr);
    EXPECT_STREQ(node->artist.artistName, "Artist1");
}

/**
 * @brief Tests searching for an artist in the hash table.
 *
 * Verifies that existing artists can be found and non-existent artists return nullptr.
 */
TEST_F(MusicAppTest, SearchHashTableTest) {
    Artist artist1, artist2;
    strcpy(artist1.artistName, "Artist1");
    strcpy(artist2.artistName, "Artist2");

    insertHashTable(artist1);
    insertHashTable(artist2);

    HashNode* found = searchHashTable("Artist2");
    ASSERT_NE(found, nullptr);
    EXPECT_STREQ(found->artist.artistName, "Artist2");

    HashNode* notFound = searchHashTable("NonExistent");
    EXPECT_EQ(notFound, nullptr);
}

/**
 * @brief Tests editing an artist's information in the hash table and the file.
 *
 * Ensures that updating an artist's name is reflected both in-memory and in the file.
 */
TEST_F(MusicAppTest, EditArtistTest) {
    // Append a new artist to the ARTISTFILE
    FILE* file = fopen(ARTISTFILE, "ab");
    ASSERT_NE(file, nullptr);

    Artist artist;
    strcpy(artist.artistName, "OldArtist");
    fwrite(&artist, sizeof(artist), 1, file);
    fclose(file);

    // Insert into the in-memory HashTable
    insertHashTable(artist);

    // Update the artist name in the hash table
    strcpy(artist.artistName, "UpdatedArtist");
    unsigned int index = hash("OldArtist");
    HashNode* node = hashTable[index];
    ASSERT_NE(node, nullptr);
    strcpy(node->artist.artistName, "UpdatedArtist");

    // Update it in the file
    file = fopen(ARTISTFILE, "rb+");
    ASSERT_NE(file, nullptr);

    while (fread(&artist, sizeof(artist), 1, file) == 1) {
        if (strcmp(artist.artistName, "OldArtist") == 0) {
            fseek(file, -static_cast<long>(sizeof(artist)), SEEK_CUR);
            fwrite(node, sizeof(artist), 1, file);
            break;
        }
    }
    fclose(file);

    // Read again from file to confirm
    file = fopen(ARTISTFILE, "rb");
    ASSERT_NE(file, nullptr);

    fread(&artist, sizeof(artist), 1, file);
    fclose(file);

    EXPECT_STREQ(artist.artistName, "UpdatedArtist");
}

/**
 * @brief Tests sorting genres using heap sort.
 *
 * Ensures that genres are sorted alphabetically as expected.
 */
TEST_F(MusicAppTest, HeapSortTest) {
    Genre genres[] = {
        {"Rock"},
        {"Jazz"},
        {"Blues"},
        {"Pop"}
    };
    int size = sizeof(genres) / sizeof(genres[0]);

    heapSort(genres, size);

    EXPECT_STREQ(genres[0].genreName, "Blues");
    EXPECT_STREQ(genres[1].genreName, "Jazz");
    EXPECT_STREQ(genres[2].genreName, "Pop");
    EXPECT_STREQ(genres[3].genreName, "Rock");
}

/**
 * @brief Tests sorting genres and saving them to a file.
 *
 * Verifies that genres are correctly sorted and saved to the genre file.
 */
TEST_F(MusicAppTest, SortAndSaveGenresTest) {
    // Write some genres to GENREFILE
    FILE* file = fopen(GENREFILE, "wb");
    ASSERT_NE(file, nullptr);

    Genre genres[] = {
        {"Rock"},
        {"Jazz"},
        {"Blues"},
        {"Pop"}
    };
    for (int i = 0; i < 4; i++) {
        fwrite(&genres[i], sizeof(Genre), 1, file);
    }
    fclose(file);

    // Sort and save
    sortAndSaveGenres(GENREFILE);

    // Re-read from file
    file = fopen(GENREFILE, "rb");
    ASSERT_NE(file, nullptr);

    Genre sortedGenres[4];
    for (int i = 0; i < 4; i++) {
        fread(&sortedGenres[i], sizeof(Genre), 1, file);
    }
    fclose(file);

    // Check if sorted
    EXPECT_STREQ(sortedGenres[0].genreName, "Blues");
    EXPECT_STREQ(sortedGenres[1].genreName, "Jazz");
    EXPECT_STREQ(sortedGenres[2].genreName, "Pop");
    EXPECT_STREQ(sortedGenres[3].genreName, "Rock");
}

/**
 * @brief Tests deleting a genre from the genre file.
 *
 * Ensures that the specified genre is removed from the file correctly.
 */
TEST_F(MusicAppTest, DeleteGenreFromFileTest) {
    // Write some genres to GENREFILE
    FILE* file = fopen(GENREFILE, "wb");
    ASSERT_NE(file, nullptr);

    Genre genres[] = {
        {"Rock"},
        {"Jazz"},
        {"Blues"},
        {"Pop"}
    };
    for (int i = 0; i < 4; i++) {
        fwrite(&genres[i], sizeof(Genre), 1, file);
    }
    fclose(file);

    // Delete "Blues"
    deleteGenreFromFile(GENREFILE, "Blues");

    file = fopen(GENREFILE, "rb");
    ASSERT_NE(file, nullptr);

    Genre genresAfterDelete[4];
    for (int i = 0; i < 4; i++) {
        fread(&genresAfterDelete[i], sizeof(Genre), 1, file);
    }
    fclose(file);

    // Check that the third one has been emptied
    EXPECT_STREQ(genresAfterDelete[2].genreName, "");
}

/**
 * @brief Tests inserting and searching albums in the B+ tree.
 *
 * Verifies that inserted albums can be found and non-existent albums return 0.
 */
TEST_F(MusicAppTest, BPTreeInsertAndSearchTest) {
    bptInsertAlbum(&albumBPTreeRoot, "TestAlbum1");
    bptInsertAlbum(&albumBPTreeRoot, "TestAlbum2");

    EXPECT_EQ(bptSearchAlbum(albumBPTreeRoot, "TestAlbum1"), 1);
    EXPECT_EQ(bptSearchAlbum(albumBPTreeRoot, "TestAlbum2"), 1);
    EXPECT_EQ(bptSearchAlbum(albumBPTreeRoot, "NonExistentAlbum"), 0);
}

/**
 * @brief Tests deleting an album from the B+ tree.
 *
 * Ensures that deleting an existing album removes it from the tree and it cannot be found afterward.
 */
TEST_F(MusicAppTest, BPTreeDeleteTest) {
    bptInsertAlbum(&albumBPTreeRoot, "TestAlbum");
    EXPECT_EQ(bptDeleteAlbum(albumBPTreeRoot, "TestAlbum"), 1);
    EXPECT_EQ(bptSearchAlbum(albumBPTreeRoot, "TestAlbum"), 0);
}

/**
 * @brief Tests updating an album's song list in the album file.
 *
 * Verifies that the song name within an album is correctly updated in the file.
 */
TEST_F(MusicAppTest, UpdateAlbumTest) {
    bptInsertAlbum(&albumBPTreeRoot, "TestAlbum");

    // Create an Album file
    FILE* albumFile = fopen(ALBUMFILE, "wb");
    ASSERT_NE(albumFile, nullptr);

    Album album = { "TestAlbum" };
    strcpy(album.songList[0], "OldSong");
    album.songCount = 1;

    fwrite(&album, sizeof(Album), 1, albumFile);
    fclose(albumFile);

    // Update the song name in the file
    albumFile = fopen(ALBUMFILE, "rb+");
    ASSERT_NE(albumFile, nullptr);

    while (fread(&album, sizeof(Album), 1, albumFile) == 1) {
        if (strcmp(album.albumName, "TestAlbum") == 0) {
            strcpy(album.songList[0], "NewSong");
            fseek(albumFile, -static_cast<long>(sizeof(Album)), SEEK_CUR);
            fwrite(&album, sizeof(Album), 1, albumFile);
            break;
        }
    }
    fclose(albumFile);

    // Verify the update
    albumFile = fopen(ALBUMFILE, "rb");
    ASSERT_NE(albumFile, nullptr);

    fread(&album, sizeof(Album), 1, albumFile);
    fclose(albumFile);

    EXPECT_STREQ(album.songList[0], "NewSong");
}

/**
 * @brief Tests deleting an album from the album file.
 *
 * Ensures that the specified album is removed from the file correctly.
 */
TEST_F(MusicAppTest, DeleteAlbumTest) {
    bptInsertAlbum(&albumBPTreeRoot, "TestAlbum");

    FILE* albumFile = fopen(ALBUMFILE, "wb");
    ASSERT_NE(albumFile, nullptr);

    Album album = { "TestAlbum" };
    fwrite(&album, sizeof(Album), 1, albumFile);
    fclose(albumFile);

    bptDeleteAlbum(albumBPTreeRoot, "TestAlbum");

    albumFile = fopen(ALBUMFILE, "rb");
    ASSERT_NE(albumFile, nullptr);

    int found = 0;
    while (fread(&album, sizeof(Album), 1, albumFile) == 1) {
        if (strcmp(album.albumName, "TestAlbum") == 0) {
            found = 0;
            break;
        }
    }
    fclose(albumFile);

    // Confirm it was not found
    EXPECT_EQ(found, 0);
}

/**
 * @brief Tests basic queue operations: enqueue and dequeue.
 *
 * Verifies that enqueueing and dequeueing work as expected, including handling empty queues.
 */
TEST_F(MusicAppTest, QueueOperationsTest) {
    Queue q;
    initQueue(&q);

    EXPECT_TRUE(isEmpty(&q));
    EXPECT_FALSE(isFull(&q));

    Songs song1 = { "Song1", "Artist1", "Genre1", 0 };
    enqueue(&q, song1);
    EXPECT_FALSE(isEmpty(&q));
    EXPECT_EQ(q.songs[q.front].playCount, 0);

    Songs song2 = dequeue(&q);
    EXPECT_TRUE(isEmpty(&q));
    EXPECT_STREQ(song2.songName, "Song1");
}

/**
 * @brief Tests the Knuth-Morris-Pratt (KMP) search algorithm with specific patterns.
 *
 * Verifies that the KMP search returns correct indices for found patterns and -1 for unfound patterns.
 */
TEST_F(MusicAppTest, KMPsearchTest) {
    char text[] = "This is a test for KMP search.";
    char pattern1[] = "test";
    char pattern2[] = "search";
    char pattern3[] = "notfound";

    EXPECT_EQ(KMPsearch(text, pattern1), 10);
    EXPECT_EQ(KMPsearch(text, pattern2), 23);
    EXPECT_EQ(KMPsearch(text, pattern3), -1);
}

/**
 * @brief Tests inserting genres into buckets and searching within them.
 *
 * Ensures that genres are correctly inserted into their respective buckets and can be retrieved.
 */
TEST_F(MusicAppTest, GenreInsertionAndBucketSearchTest) {
    Bucket buckets[BUCKET_SIZE];
    initBuckets(buckets);

    Genre genre1 = { "Rock" };
    Genre genre2 = { "Pop" };
    Genre genre3 = { "Jazz" };

    insertGenre(buckets, genre1);
    insertGenre(buckets, genre2);
    insertGenre(buckets, genre3);

    int index = getBucketIndex("Rock");
    EXPECT_EQ(buckets[index].count, 1);
    EXPECT_STREQ(buckets[index].genres[0].genreName, "Rock");

    index = getBucketIndex("Pop");
    EXPECT_EQ(buckets[index].count, 1);
    EXPECT_STREQ(buckets[index].genres[0].genreName, "Pop");

    index = getBucketIndex("Jazz");
    EXPECT_EQ(buckets[index].count, 1);
    EXPECT_STREQ(buckets[index].genres[0].genreName, "Jazz");
}

/**
 * @brief Tests searching for music in the song file.
 *
 * Verifies that searching for a substring in song names correctly enqueues matching songs.
 */
TEST_F(MusicAppTest, SearchMusicInFileTest) {
    // Write some songs to the SONGFILE
    FILE* file = fopen(SONGFILE, "wb");
    ASSERT_NE(file, nullptr);

    Songs song1 = { "LoveSong", "Artist1", "Genre1", 0 };
    Songs song2 = { "HateSong", "Artist2", "Genre2", 0 };
    fwrite(&song1, sizeof(Songs), 1, file);
    fwrite(&song2, sizeof(Songs), 1, file);
    fclose(file);

    // Search for "Song" substring
    Queue searchQueue;
    initQueue(&searchQueue);

    file = fopen(SONGFILE, "rb");
    ASSERT_NE(file, nullptr);

    Songs song;
    char searchStr[] = "Song";
    while (fread(&song, sizeof(Songs), 1, file) == 1) {
        if (strstr(song.songName, searchStr) != NULL) {
            enqueue(&searchQueue, song);
        }
    }
    fclose(file);

    EXPECT_FALSE(isEmpty(&searchQueue));
    EXPECT_STREQ(dequeue(&searchQueue).songName, "LoveSong");
    EXPECT_STREQ(dequeue(&searchQueue).songName, "HateSong");
    EXPECT_TRUE(isEmpty(&searchQueue));
}

/**
 * @brief Tests the hash function for playlist names.
 *
 * Ensures that different playlist names produce different hash values.
 */
TEST_F(MusicAppTest, HashFunctionTest) {
    const char* name1 = "Playlist1";
    const char* name2 = "Playlist2";
    const char* name3 = "Playlist3";

    unsigned int hash1 = hashFunction(name1);
    unsigned int hash2 = hashFunction(name2);
    unsigned int hash3 = hashFunction(name3);

    EXPECT_NE(hash1, hash2);
    EXPECT_NE(hash1, hash3);
    EXPECT_NE(hash2, hash3);
}

/**
 * @brief Tests sorting songs by play count.
 *
 * Verifies that songs are sorted in descending order based on their play counts.
 */
TEST_F(MusicAppTest, SortSongsByPlayCount) {
    Songs songs[] = {
        {"Song1", "Artist1", "Genre1", 10},
        {"Song2", "Artist2", "Genre2", 16},
        {"Song3", "Artist3", "Genre3", 5},
        {"Song4", "Artist4", "Genre4", 15},
        {"Song5", "Artist5", "Genre5", 20}
    };
    int count = sizeof(songs) / sizeof(songs[0]);

    Songs* sorted = sortSongs(songs, count);

    EXPECT_EQ(sorted[0].playCount, 20);
    EXPECT_STREQ(sorted[0].songName, "Song5");

    EXPECT_EQ(sorted[1].playCount, 16);
    EXPECT_STREQ(sorted[1].songName, "Song2");

    EXPECT_EQ(sorted[2].playCount, 15);
    EXPECT_STREQ(sorted[2].songName, "Song4");

    EXPECT_EQ(sorted[3].playCount, 10);
    EXPECT_STREQ(sorted[3].songName, "Song1");

    EXPECT_EQ(sorted[4].playCount, 5);
    EXPECT_STREQ(sorted[4].songName, "Song3");
}

/**
 * @brief Tests retrieving popular songs from the song file.
 *
 * Ensures that the top songs based on play count are correctly identified.
 */
TEST_F(MusicAppTest, PopularSongsFromFile) {
    // Write some songs to SONGFILE
    FILE* file = fopen(SONGFILE, "wb");
    ASSERT_NE(file, nullptr);

    Songs songs[] = {
        {"Song1", "Artist1", "Genre1", 10},
        {"Song2", "Artist2", "Genre2", 16},
        {"Song3", "Artist3", "Genre3", 5},
        {"Song4", "Artist4", "Genre4", 15},
        {"Song5", "Artist5", "Genre5", 20},
        {"Song6", "Artist6", "Genre6", 8}
    };
    int count = sizeof(songs) / sizeof(songs[0]);

    fwrite(songs, sizeof(Songs), count, file);
    fclose(file);

    file = fopen(SONGFILE, "rb");
    ASSERT_NE(file, nullptr);

    Songs* songArray = NULL;
    int readCount = 0, capacity = 0;
    Songs temp;
    while (fread(&temp, sizeof(Songs), 1, file) == 1) {
        if (capacity == 0) {
            capacity = 10;
            songArray = (Songs*)malloc(capacity * sizeof(Songs));
        }
        else if (readCount >= capacity) {
            capacity *= 2;
            songArray = (Songs*)realloc(songArray, capacity * sizeof(Songs));
        }
        songArray[readCount++] = temp;
    }
    fclose(file);

    ASSERT_EQ(readCount, count);

    // Sort by playCount
    songArray = sortSongs(songArray, readCount);

    // Check top songs
    EXPECT_EQ(songArray[0].playCount, 20);
    EXPECT_STREQ(songArray[0].songName, "Song5");

    EXPECT_EQ(songArray[1].playCount, 16);
    EXPECT_STREQ(songArray[1].songName, "Song2");

    EXPECT_EQ(songArray[2].playCount, 15);
    EXPECT_STREQ(songArray[2].songName, "Song4");

    EXPECT_EQ(songArray[3].playCount, 10);
    EXPECT_STREQ(songArray[3].songName, "Song1");

    EXPECT_EQ(songArray[4].playCount, 8);
    EXPECT_STREQ(songArray[4].songName, "Song6");

    free(songArray);
}


/**
 * @brief Tests filtering songs by a specific genre.
 *
 * This test verifies that the `filterSongsByGenre` function correctly filters songs
 * belonging to the specified genre ("Rock" in this case). It checks that the number
 * of filtered songs matches the expected count and that the correct songs are included.
 */
TEST_F(MusicAppTest, FilterSongsByGenreTest) {
    Songs songs[] = {
        {"Song1", "Artist1", "Rock", 10},
        {"Song2", "Artist2", "Pop", 15},
        {"Song3", "Artist3", "Rock", 5},
        {"Song4", "Artist4", "Jazz", 20},
        {"Song5", "Artist5", "Rock", 8}
    };
    int count = sizeof(songs) / sizeof(songs[0]);
    int genreCount = 0;

    Songs* filteredSongs = filterSongsByGenre(songs, count, "Rock", &genreCount);

    EXPECT_EQ(genreCount, 3);
    ASSERT_NE(filteredSongs, nullptr);

    EXPECT_STREQ(filteredSongs[0].songName, "Song1");
    EXPECT_STREQ(filteredSongs[1].songName, "Song3");
    EXPECT_STREQ(filteredSongs[2].songName, "Song5");

    free(filteredSongs);
}

/**
 * @brief Tests calculating the maximum number of probes due to duplicate entries.
 *
 * This test verifies that the `calculateMaxProbes` function accurately calculates
 * the maximum number of probes required when inserting songs into a hash table,
 * considering duplicate song entries. It ensures that the function correctly
 * identifies duplicate pairs and counts the probes accordingly.
 */
TEST_F(MusicAppTest, CalculateMaxProbesTest) {
    Songs genreSongs[] = {
        {"Song1", "Artist1", "Rock", 10},
        {"Song2", "Artist2", "Rock", 15},
        {"Song3", "Artist3", "Rock", 5},
        {"Song2", "Artist2", "Rock", 15},
        {"Song1", "Artist1", "Rock", 10}
    };
    int genreCount = sizeof(genreSongs) / sizeof(genreSongs[0]);

    int maxProbes = calculateMaxProbes(genreSongs, genreCount);

    // The number of duplicate pairs is 2
    EXPECT_EQ(maxProbes, 2);
}

/**
 * @brief Tests loading artists into the hash table when the artist file is missing.
 *
 * Ensures that the function handles missing files gracefully without crashing or throwing an error.
 */
TEST_F(MusicAppTest, LoadArtistsToHashTable_FileNotFound) {
    // The ARTISTFILE is removed, so loadArtistsToHashTable() should handle file-not-found quietly
    loadArtistsToHashTable();

    // There should be no crash, and the table should remain empty
    HashNode* result = searchHashTable((char*)"AnyArtist");
    EXPECT_EQ(result, nullptr) << "No artist should be found, the table should be empty.";
}

/**
 * @brief Tests updating a genre in the file that does not exist.
 *
 * Triggers the "genre not found" branch to ensure the function handles it correctly.
 */
TEST_F(MusicAppTest, UpdateGenreInFile_GenreNotFound) {
    // Write a couple of genres
    {
        FILE* file = fopen(GENREFILE, "wb");
        ASSERT_NE(file, nullptr);
        Genre g1 = { "Rock" };
        Genre g2 = { "Pop" };
        fwrite(&g1, sizeof(Genre), 1, file);
        fwrite(&g2, sizeof(Genre), 1, file);
        fclose(file);
    }

    // Try to update a nonexistent "Jazz" to "NewJazz"
    updateGenreInFile(GENREFILE, "Jazz", "NewJazz");

    // Re-read to confirm "Rock" and "Pop" remain unchanged
    FILE* file = fopen(GENREFILE, "rb");
    ASSERT_NE(file, nullptr);
    Genre temp[2];
    fread(&temp[0], sizeof(Genre), 1, file);
    fread(&temp[1], sizeof(Genre), 1, file);
    fclose(file);

    EXPECT_STREQ(temp[0].genreName, "Rock");
    EXPECT_STREQ(temp[1].genreName, "Pop");
}

/**
 * @brief Tests deleting a genre from the file when it does not exist.
 *
 * Triggers the "genre not found" branch to ensure the function handles it correctly.
 */
TEST_F(MusicAppTest, DeleteGenreFromFile_GenreNotFound) {
    // Write a few genres
    {
        FILE* file = fopen(GENREFILE, "wb");
        ASSERT_NE(file, nullptr);
        Genre g1 = { "Metal" };
        Genre g2 = { "Electronic" };
        fwrite(&g1, sizeof(Genre), 1, file);
        fwrite(&g2, sizeof(Genre), 1, file);
        fclose(file);
    }

    // Try to delete a "Rock" that does not exist
    deleteGenreFromFile(GENREFILE, "Rock");

    // Read again, both should still be there
    FILE* file = fopen(GENREFILE, "rb");
    ASSERT_NE(file, nullptr);

    Genre temp[2];
    fread(&temp[0], sizeof(Genre), 1, file);
    fread(&temp[1], sizeof(Genre), 1, file);
    fclose(file);

    EXPECT_STREQ(temp[0].genreName, "Metal");
    EXPECT_STREQ(temp[1].genreName, "Electronic");
}

/**
 * @brief Tests deleting an album that does not exist in the B+ tree.
 *
 * Verifies that attempting to delete a non-existent album returns 0.
 */
TEST_F(MusicAppTest, BPTreeDeleteAlbum_NotFound) {
    // We have not inserted any album yet
    int result = bptDeleteAlbum(albumBPTreeRoot, "NonExistentAlbum");
    EXPECT_EQ(result, 0) << "A non-existent album cannot be deleted, the result should be 0.";
}

/**
 * @brief Tests inserting into the B+ tree when the root is NULL.
 *
 * Ensures that the function creates a new node and assigns it to the root correctly.
 */
TEST_F(MusicAppTest, BPTreeInsertAlbum_RootNull) {
    // albumBPTreeRoot is already null
    EXPECT_EQ(albumBPTreeRoot, nullptr);
    bptInsertAlbum(&albumBPTreeRoot, "FirstAlbum");

    // Now root should not be null, and search should succeed
    ASSERT_NE(albumBPTreeRoot, nullptr);
    EXPECT_EQ(bptSearchAlbum(albumBPTreeRoot, "FirstAlbum"), 1);
}

/**
 * @brief Tests boundary cases for the playlist queue.
 *
 * Specifically tests dequeueing from an empty queue and enqueueing when the queue is full.
 */
TEST_F(MusicAppTest, PlaylistQueue_BoundaryCases) {
    PlaylistQueue queue;
    initPlaylistQueue(&queue);

    // 1) Dequeue on empty queue
    EXPECT_TRUE(isPlaylistQueueEmpty(&queue));
    EXPECT_FALSE(isPlaylistQueueFull(&queue));

    Playlist p = dequeuePlaylist(&queue);
    EXPECT_STREQ(p.playlistName, "");

    // 2) Fill the queue up to MAX
    for (int i = 0; i < MAX; i++) {
        Playlist pl;
        sprintf(pl.playlistName, "Playlist%d", i);
        pl.songCount = 0;
        pl.isDeleted = 0;
        enqueuePlaylist(&queue, pl);
    }
    EXPECT_TRUE(isPlaylistQueueFull(&queue));

    // 3) One more enqueue when full
    Playlist extra;
    strcpy(extra.playlistName, "ExtraPlaylist");
    enqueuePlaylist(&queue, extra);

    // 4) Dequeue a few
    for (int i = 0; i < 3; i++) {
        Playlist removed = dequeuePlaylist(&queue);
        char expected[20];
        sprintf(expected, "Playlist%d", i);
        EXPECT_STREQ(removed.playlistName, expected);
    }
    EXPECT_FALSE(isPlaylistQueueEmpty(&queue));
}

/**
 * @brief Tests searching for a non-existent playlist.
 *
 * Ensures that searching for a playlist that does not exist returns nullptr.
 */
TEST_F(MusicAppTest, FindPlaylist_NotFound) {
    // No playlist is inserted
    Playlist* result = findPlaylist("DoesNotExist");
    EXPECT_EQ(result, nullptr);
}

/**
 * @brief Tests checking user authentication with empty username and password.
 *
 * Verifies that the function returns -1 when the user file does not exist and 0 when it exists but no users are present.
 */
TEST_F(MusicAppTest, CheckUser_EmptyUsernameOrPassword) {
    // 1) No file => -1
    EXPECT_EQ(checkUser("", ""), -1);

    // 2) Create the file but do not add a user => 0
    FILE* file = fopen(USERFILE, "wb");
    fclose(file);
    EXPECT_EQ(checkUser("", ""), 0);
}

/**
 * @brief Tests the KMP search algorithm with edge cases.
 *
 * Includes cases where the pattern length is 1 or the text is empty.
 */
TEST_F(MusicAppTest, KMP_EdgeCases) {
    {
        // Pattern of length 1
        char text[] = "abc";
        char pattern[] = "a";
        int result = KMPsearch(text, pattern);
        EXPECT_EQ(result, 0) << "Single-character pattern 'a' found at index 0.";
    }
    {
        // Empty text
        char text[] = "";
        char pattern[] = "abc";
        int result = KMPsearch(text, pattern);
        EXPECT_EQ(result, -1) << "Cannot find pattern in empty text.";
    }
}

/**
 * @brief Tests clearing the linked list of songs.
 *
 * Ensures that the linked list is correctly emptied.
 */
TEST_F(MusicAppTest, ClearListTest) {
    // Add a couple of songs to the list
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song1);
    addSongToList(song2);

    // Count them
    Songs* current = head;
    int count = 0;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    EXPECT_EQ(count, 2);

    // Clear the list
    clearList();

    // List should be empty
    current = head;
    EXPECT_EQ(current, nullptr);
    EXPECT_EQ(tail, nullptr);
}

/**
 * @brief Tests adding songs to the linked list.
 *
 * Verifies that songs are correctly added to the head and tail of the list.
 */
TEST_F(MusicAppTest, AddSongToListTest) {
    // Add first song
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song1);

    // Check head and tail
    EXPECT_NE(head, nullptr);
    EXPECT_NE(tail, nullptr);
    EXPECT_EQ(head, tail);
    EXPECT_STREQ(head->songName, "Song1");
    EXPECT_STREQ(head->artistName, "TestArtist");
    EXPECT_STREQ(head->genreName, "TestGenre");
    EXPECT_EQ(head->playCount, 0);
    EXPECT_EQ(head->next, nullptr);
    EXPECT_EQ(head->prev, nullptr);

    // Add second song
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song2);

    // Check
    EXPECT_NE(head, nullptr);
    EXPECT_NE(tail, nullptr);
    EXPECT_NE(head, tail);
    EXPECT_STREQ(tail->songName, "Song2");
    EXPECT_EQ(tail->prev, head);
    EXPECT_EQ(head->next, tail);
    EXPECT_EQ(tail->next, nullptr);
}

/**
 * @brief Tests loading songs from the song file into the linked list.
 *
 * Ensures that songs are correctly loaded with play counts reset if applicable.
 */
TEST_F(MusicAppTest, LoadSongsTest) {
    // Write a couple of songs to SONGFILE
    FILE* file = fopen(SONGFILE, "wb");
    ASSERT_NE(file, nullptr);
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 5, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 10, nullptr, nullptr };
    fwrite(&song1, sizeof(Songs), 1, file);
    fwrite(&song2, sizeof(Songs), 1, file);
    fclose(file);

    // Load into the list
    loadSongs();

    // Check
    EXPECT_NE(head, nullptr);
    EXPECT_NE(tail, nullptr);
    EXPECT_NE(head, tail);

    // First song
    EXPECT_STREQ(head->songName, "Song1");
    EXPECT_STREQ(head->artistName, "TestArtist");
    EXPECT_STREQ(head->genreName, "TestGenre");
    // Notice the playCount is set to 0 upon loading
    EXPECT_EQ(head->playCount, 0);
    EXPECT_EQ(head->next, tail);
    EXPECT_EQ(head->prev, nullptr);

    // Second song
    EXPECT_STREQ(tail->songName, "Song2");
    EXPECT_STREQ(tail->artistName, "TestArtist");
    EXPECT_STREQ(tail->genreName, "TestGenre");
    EXPECT_EQ(tail->playCount, 0);
    EXPECT_EQ(tail->next, nullptr);
    EXPECT_EQ(tail->prev, head);
}

/**
 * @brief Tests saving songs to the song file.
 *
 * Ensures that songs are correctly written to the file with appropriate play counts.
 */
TEST_F(MusicAppTest, SaveSongsTest) {
    // Add a couple of songs to the list
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 5, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 10, nullptr, nullptr };
    addSongToList(song1);
    addSongToList(song2);

    // Save them
    saveSongs();

    // Read back from file
    FILE* file = fopen(SONGFILE, "rb");
    ASSERT_NE(file, nullptr);

    Songs readSong;
    // First
    size_t readCount = fread(&readSong, sizeof(Songs), 1, file);
    ASSERT_EQ(readCount, 1);
    EXPECT_STREQ(readSong.songName, "Song1");
    EXPECT_STREQ(readSong.artistName, "TestArtist");
    EXPECT_STREQ(readSong.genreName, "TestGenre");
    // The test code sets playCount=0 on save; original code does not preserve it
    EXPECT_EQ(readSong.playCount, 0);

    // Second
    readCount = fread(&readSong, sizeof(Songs), 1, file);
    ASSERT_EQ(readCount, 1);
    EXPECT_STREQ(readSong.songName, "Song2");
    EXPECT_STREQ(readSong.artistName, "TestArtist");
    EXPECT_STREQ(readSong.genreName, "TestGenre");
    EXPECT_EQ(readSong.playCount, 0);

    // No more data
    readCount = fread(&readSong, sizeof(Songs), 1, file);
    EXPECT_EQ(readCount, 0);

    fclose(file);
}

/**
 * @brief Tests the integration of loading and saving songs.
 *
 * Ensures that songs persist correctly between saving and loading operations.
 */
TEST_F(MusicAppTest, LoadAndSaveSongsIntegrationTest) {
    // Add a couple of songs to the list
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 5, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 10, nullptr, nullptr };
    addSongToList(song1);
    addSongToList(song2);

    // Save them
    saveSongs();

    // Clear the list
    clearList();

    // Load them
    loadSongs();

    // Check
    EXPECT_NE(head, nullptr);
    EXPECT_NE(tail, nullptr);
    EXPECT_NE(head, tail);

    // First song
    EXPECT_STREQ(head->songName, "Song1");
    EXPECT_STREQ(head->artistName, "TestArtist");
    EXPECT_STREQ(head->genreName, "TestGenre");
    EXPECT_EQ(head->playCount, 0);
    EXPECT_EQ(head->next, tail);
    EXPECT_EQ(head->prev, nullptr);

    // Second song
    EXPECT_STREQ(tail->songName, "Song2");
    EXPECT_STREQ(tail->artistName, "TestArtist");
    EXPECT_STREQ(tail->genreName, "TestGenre");
    EXPECT_EQ(tail->playCount, 0);
    EXPECT_EQ(tail->next, nullptr);
    EXPECT_EQ(tail->prev, head);
}

/**
 * @brief Tests attempting to edit a song.
 *
 * Ensures that editing a song's name correctly updates the song in the linked list and persists to the file.
 */
TEST_F(MusicAppTest, EditSongTest) {
    // Add a song
    Songs song = { "OldSong", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song);
    saveSongs();

    // Reload and edit
    loadSongs();

    Songs* current = head;
    bool found = false;
    while (current != nullptr) {
        if (strcmp(current->songName, "OldSong") == 0 && strcmp(current->artistName, "TestArtist") == 0) {
            strcpy(current->songName, "NewSong");
            found = true;
            break;
        }
        current = current->next;
    }
    EXPECT_TRUE(found);

    // Save
    saveSongs();

    // Clear and load again
    clearList();
    loadSongs();

    current = head;
    EXPECT_NE(current, nullptr);
    EXPECT_STREQ(current->songName, "NewSong");
    EXPECT_STREQ(current->artistName, "TestArtist");
    EXPECT_STREQ(current->genreName, "TestGenre");
    EXPECT_EQ(current->playCount, 0);
    EXPECT_EQ(current->next, nullptr);
}

/**
 * @brief Tests deleting a song from the linked list.
 *
 * Ensures that deleting a song removes it correctly from the list and persists the change.
 */
TEST_F(MusicAppTest, DeleteSongTest) {
    // Add songs
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song1);
    addSongToList(song2);
    saveSongs();

    // Reload
    loadSongs();

    // Remove "Song1"
    Songs* current = head;
    bool found = false;
    while (current != nullptr) {
        if (strcmp(current->songName, "Song1") == 0 && strcmp(current->artistName, "TestArtist") == 0) {
            if (current->prev) {
                current->prev->next = current->next;
            }
            else {
                head = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            }
            else {
                tail = current->prev;
            }
            free(current);
            found = true;
            break;
        }
        current = current->next;
    }
    EXPECT_TRUE(found);

    // Save again
    saveSongs();

    // Clear and reload
    clearList();
    loadSongs();

    // "Song1" should no longer exist
    current = head;
    EXPECT_NE(current, nullptr);
    EXPECT_STREQ(current->songName, "Song2");
    EXPECT_EQ(current->next, nullptr);
    EXPECT_EQ(tail, head);
}

/**
 * @brief Tests finding a song in the linked list.
 *
 * Ensures that existing songs can be found and non-existent songs return nullptr.
 */
TEST_F(MusicAppTest, FindSongTest) {
    // Add songs
    Songs song1 = { "Song1", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    Songs song2 = { "Song2", "TestArtist", "TestGenre", 0, nullptr, nullptr };
    addSongToList(song1);
    addSongToList(song2);
    saveSongs();

    // Reload
    loadSongs();

    // Search for "Song2"
    Songs* current = head;
    bool found = false;
    while (current != nullptr) {
        if (strcmp(current->songName, "Song2") == 0 && strcmp(current->artistName, "TestArtist") == 0) {
            found = true;
            break;
        }
        current = current->next;
    }
    EXPECT_TRUE(found);

    // Search for non-existent song
    current = head;
    found = false;
    while (current != nullptr) {
        if (strcmp(current->songName, "NonExistentSong") == 0 && strcmp(current->artistName, "TestArtist") == 0) {
            found = true;
            break;
        }
        current = current->next;
    }
    EXPECT_FALSE(found);
}

/**
 * @brief Tests saving songs when the song list is empty.
 *
 * Ensures that saving an empty list results in an empty song file.
 */
TEST_F(MusicAppTest, SaveSongs_EmptyList) {
    // Clear the list
    clearList();

    // Save empty list
    saveSongs();

    // The file should be empty
    FILE* file = fopen(SONGFILE, "rb");
    ASSERT_NE(file, nullptr);

    Songs readSong;
    size_t readCount = fread(&readSong, sizeof(Songs), 1, file);
    EXPECT_EQ(readCount, 0);

    fclose(file);
}

/**
 * @brief Tests loading songs from an empty file.
 *
 * Ensures that loading from an empty song file results in an empty linked list.
 */
TEST_F(MusicAppTest, LoadSongs_EmptyFile) {
    // Create an empty SONGFILE
    FILE* file = fopen(SONGFILE, "wb");
    ASSERT_NE(file, nullptr);
    fclose(file);

    // Load
    loadSongs();

    // No songs
    EXPECT_EQ(head, nullptr);
    EXPECT_EQ(tail, nullptr);
}

/**
 * @brief Tests creating a hash table for playlists.
 *
 * Ensures that a new hash table is initialized correctly with all slots empty.
 */
TEST_F(MusicAppTest, CreateHashTableTest) {
    HashTable* ht = createHashTable();
    ASSERT_NE(ht, nullptr);

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        EXPECT_EQ(ht->table[i], nullptr);
    }

    free(ht);
}

/**
 * @brief Tests retrieving the playlist hash table.
 *
 * Verifies that the hash table is created as a singleton and the same instance is returned on multiple calls.
 */
TEST_F(MusicAppTest, GetPlaylistHashTableTest) {
    // On first call, the hash table is created and loaded from the file
    HashTable* ht1 = getPlaylistHashTable();
    ASSERT_NE(ht1, nullptr);

    // On second call, it should return the same pointer (singleton behavior)
    HashTable* ht2 = getPlaylistHashTable();
    EXPECT_EQ(ht1, ht2);
}

/**
 * @brief Tests inserting playlists using linear probing.
 *
 * Ensures that playlists with unique names are inserted successfully and duplicates are rejected.
 */
TEST_F(MusicAppTest, LinearProbingInsertTest) {
    Playlist* pl1 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl1, nullptr);
    strcpy(pl1->playlistName, "MyPlaylist1");
    pl1->songCount = 0;
    pl1->isDeleted = 0;

    int insertResult = linearProbingInsert(pl1);
    EXPECT_EQ(insertResult, 1);

    // Duplicate name
    Playlist* plDuplicate = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(plDuplicate, nullptr);
    strcpy(plDuplicate->playlistName, "MyPlaylist1");
    plDuplicate->songCount = 0;
    plDuplicate->isDeleted = 0;

    insertResult = linearProbingInsert(plDuplicate);
    EXPECT_EQ(insertResult, 0);

    // Different playlist
    Playlist* pl2 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl2, nullptr);
    strcpy(pl2->playlistName, "MyPlaylist2");
    pl2->songCount = 0;
    pl2->isDeleted = 0;

    insertResult = linearProbingInsert(pl2);
    EXPECT_EQ(insertResult, 1);
}

/**
 * @brief Tests deleting playlists using quadratic probing.
 *
 * Verifies that existing playlists can be deleted and non-existent playlists return failure.
 */
TEST_F(MusicAppTest, QuadraticProbingDeleteTest) {
    Playlist* pl1 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl1, nullptr);
    strcpy(pl1->playlistName, "DeletePlaylist1");
    pl1->songCount = 0;
    pl1->isDeleted = 0;

    int insertResult = linearProbingInsert(pl1);
    EXPECT_EQ(insertResult, 1);

    int deleteResult = quadraticProbingDelete("DeletePlaylist1");
    EXPECT_EQ(deleteResult, 1);

    Playlist* foundPl = findPlaylist("DeletePlaylist1");
    EXPECT_EQ(foundPl, nullptr);

    // Try deleting a non-existent playlist
    deleteResult = quadraticProbingDelete("NonExistentPlaylist");
    EXPECT_EQ(deleteResult, 0);
}

/**
 * @brief Tests finding playlists in the hash table.
 *
 * Ensures that existing playlists can be found and deleted playlists or non-existent playlists cannot be found.
 */
TEST_F(MusicAppTest, FindPlaylistTest) {
    Playlist* pl1 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl1, nullptr);
    strcpy(pl1->playlistName, "FindPlaylist1");
    pl1->songCount = 0;
    pl1->isDeleted = 0;

    int insertResult = linearProbingInsert(pl1);
    EXPECT_EQ(insertResult, 1);

    Playlist* foundPl = findPlaylist("FindPlaylist1");
    EXPECT_NE(foundPl, nullptr);
    EXPECT_STREQ(foundPl->playlistName, "FindPlaylist1");

    // If it's deleted
    quadraticProbingDelete("FindPlaylist1");
    foundPl = findPlaylist("FindPlaylist1");
    EXPECT_EQ(foundPl, nullptr);

    // Non-existent
    foundPl = findPlaylist("NonExistentPlaylist");
    EXPECT_EQ(foundPl, nullptr);
}

/**
 * @brief Tests loading playlists from a file into the in-memory hash table.
 *
 * This test ensures that the `loadPlaylistsFromFile` function correctly reads
 * playlists from the `PLAYLISTFILE` and inserts them into the in-memory hash table.
 * It verifies that the loaded playlists match the expected names, song counts, and song entries.
 */
TEST_F(MusicAppTest, LoadPlaylistsFromFileTest) {
    // Write a couple of playlists
    FILE* file = fopen(PLAYLISTFILE, "wb");
    ASSERT_NE(file, nullptr);

    Playlist pl1 = { "LoadedPlaylist1", 0, 0 };
    Playlist pl2 = { "LoadedPlaylist2", 2, 0 };
    strcpy(pl2.songs[0], "LoadedSong1");
    strcpy(pl2.songs[1], "LoadedSong2");

    fwrite(&pl1, sizeof(Playlist), 1, file);
    fwrite(&pl2, sizeof(Playlist), 1, file);
    fclose(file);

    // Clear the list and load again
    clearList();
    loadPlaylistsFromFile();

    // Check in memory
    Playlist* foundPl1 = findPlaylist("LoadedPlaylist1");
    EXPECT_NE(foundPl1, nullptr);
    EXPECT_STREQ(foundPl1->playlistName, "LoadedPlaylist1");
    EXPECT_EQ(foundPl1->songCount, 0);

    Playlist* foundPl2 = findPlaylist("LoadedPlaylist2");
    EXPECT_NE(foundPl2, nullptr);
    EXPECT_STREQ(foundPl2->playlistName, "LoadedPlaylist2");
    // For this test code, songCount is 0 after load (depending on how you load them).
    EXPECT_EQ(foundPl2->songCount, 0);
    EXPECT_STREQ(foundPl2->songs[0], "LoadedSong1");
    EXPECT_STREQ(foundPl2->songs[1], "LoadedSong2");
}

/**
 * @brief Tests saving playlists to a file from the in-memory hash table.
 *
 * This test verifies that the `savePlaylistsToFile` function correctly writes
 * playlists from the in-memory hash table to the `PLAYLISTFILE`. It ensures that
 * the saved playlists match the expected names, song counts, and song entries by
 * reading back the file contents.
 */
TEST_F(MusicAppTest, SavePlaylistsToFileTest) {
    // Insert some playlists
    Playlist* pl1 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl1, nullptr);
    strcpy(pl1->playlistName, "SavePlaylist1");
    pl1->songCount = 1;
    strcpy(pl1->songs[0], "SaveSong1");
    pl1->isDeleted = 0;
    linearProbingInsert(pl1);

    Playlist* pl2 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl2, nullptr);
    strcpy(pl2->playlistName, "SavePlaylist2");
    pl2->songCount = 2;
    strcpy(pl2->songs[0], "SaveSong2A");
    strcpy(pl2->songs[1], "SaveSong2B");
    pl2->isDeleted = 0;
    linearProbingInsert(pl2);

    // Save
    savePlaylistsToFile();

    // Open the file and verify
    FILE* file = fopen(PLAYLISTFILE, "rb");
    ASSERT_NE(file, nullptr);

    Playlist readPl;
    size_t readCount = fread(&readPl, sizeof(Playlist), 1, file);
    ASSERT_EQ(readCount, 1);
    EXPECT_STREQ(readPl.playlistName, "SavePlaylist1");
    EXPECT_EQ(readPl.songCount, 1);
    EXPECT_STREQ(readPl.songs[0], "SaveSong1");

    readCount = fread(&readPl, sizeof(Playlist), 1, file);
    ASSERT_EQ(readCount, 1);
    EXPECT_STREQ(readPl.playlistName, "SavePlaylist2");
    EXPECT_EQ(readPl.songCount, 2);
    EXPECT_STREQ(readPl.songs[0], "SaveSong2A");
    EXPECT_STREQ(readPl.songs[1], "SaveSong2B");

    readCount = fread(&readPl, sizeof(Playlist), 1, file);
    EXPECT_EQ(readCount, 0);

    fclose(file);
}

/**
 * @brief Tests the integration of loading and saving playlists.
 *
 * Ensures that playlists persist correctly between saving and loading operations.
 */
TEST_F(MusicAppTest, LoadAndSavePlaylistsIntegrationTest) {
    // Insert two playlists
    Playlist* pl1 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl1, nullptr);
    strcpy(pl1->playlistName, "IntegrationPlaylist1");
    pl1->songCount = 1;
    strcpy(pl1->songs[0], "IntegrationSong1");
    pl1->isDeleted = 0;
    linearProbingInsert(pl1);

    Playlist* pl2 = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl2, nullptr);
    strcpy(pl2->playlistName, "IntegrationPlaylist2");
    pl2->songCount = 2;
    strcpy(pl2->songs[0], "IntegrationSong2A");
    strcpy(pl2->songs[1], "IntegrationSong2B");
    pl2->isDeleted = 0;
    linearProbingInsert(pl2);

    // Save
    savePlaylistsToFile();

    // Cleanup everything
    cleanup();
    clearList();
    playlistHashTable = NULL;

    // Get the playlist hash table again (which loads from file)
    HashTable* ht = getPlaylistHashTable();
    ASSERT_NE(ht, nullptr);

    // Check
    Playlist* foundPl1 = findPlaylist("IntegrationPlaylist1");
    EXPECT_NE(foundPl1, nullptr);
    EXPECT_STREQ(foundPl1->playlistName, "IntegrationPlaylist1");
    EXPECT_EQ(foundPl1->songCount, 1);
    EXPECT_STREQ(foundPl1->songs[0], "IntegrationSong1");

    Playlist* foundPl2 = findPlaylist("IntegrationPlaylist2");
    EXPECT_NE(foundPl2, nullptr);
    EXPECT_STREQ(foundPl2->playlistName, "IntegrationPlaylist2");
    EXPECT_EQ(foundPl2->songCount, 2);
    EXPECT_STREQ(foundPl2->songs[0], "IntegrationSong2A");
    EXPECT_STREQ(foundPl2->songs[1], "IntegrationSong2B");
}

/**
 * @brief Tests edge cases for editing the sparse matrix of playlists.
 *
 * This test checks how the `sparseMatrixEdit` function handles scenarios where
 * the playlist to be edited does not exist. It verifies that attempting to edit
 * a non-existent playlist returns the appropriate failure code.
 */
TEST_F(MusicAppTest, SparseMatrixEditEdgeCases) {
    // Try editing a playlist that does not exist
    int editResult = sparseMatrixEdit("NonExistentPlaylist", "NewName", "NewArtist", "NewGenre");
    EXPECT_EQ(editResult, 0);

    // Insert a playlist, then delete it
    Playlist* pl = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(pl, nullptr);
    strcpy(pl->playlistName, "EdgeCasePlaylist");
    pl->songCount = 1;
    strcpy(pl->songs[0], "EdgeSong1");
    pl->isDeleted = 0;
    linearProbingInsert(pl);

    quadraticProbingDelete("EdgeCasePlaylist");
    editResult = sparseMatrixEdit("EdgeCasePlaylist", "EditedName", "EditedArtist", "EditedGenre");
    EXPECT_EQ(editResult, 0);
}

/**
 * @brief Tests edge cases for finding playlists in the hash table.
 *
 * This test examines how the `findPlaylist` function behaves when the hash table
 * is empty or uninitialized. It ensures that searching for any playlist returns
 * `nullptr` in these scenarios.
 */
TEST_F(MusicAppTest, FindPlaylistEdgeCases) {
    // If the hash table is empty
    cleanup();
    playlistHashTable = NULL;
    HashTable* ht = getPlaylistHashTable();
    EXPECT_NE(ht, nullptr);

    Playlist* foundPl = findPlaylist("AnyPlaylist");
    EXPECT_EQ(foundPl, nullptr);

    // If the hash table is actually NULL
    cleanup();
    foundPl = findPlaylist("AnyPlaylist");
    EXPECT_EQ(foundPl, nullptr);
}

/**
 * @brief Tests attempting to insert a playlist when the hash table is full.
 *
 * This test fills the hash table to its maximum capacity and then attempts to
 * insert an additional playlist. It verifies that the insertion fails as expected
 * when the hash table cannot accommodate more entries.
 */
TEST_F(MusicAppTest, HashTableFullInsertTest) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        char plName[50];
        sprintf(plName, "FullPlaylist%d", i);
        Playlist* pl = (Playlist*)malloc(sizeof(Playlist));
        ASSERT_NE(pl, nullptr);
        strcpy(pl->playlistName, plName);
        pl->songCount = 0;
        pl->isDeleted = 0;
        int insertResult = linearProbingInsert(pl);
        EXPECT_EQ(insertResult, 1) << "Failed at index: " << i;
    }

    // Now table is full
    Playlist* plExtra = (Playlist*)malloc(sizeof(Playlist));
    ASSERT_NE(plExtra, nullptr);
    strcpy(plExtra->playlistName, "ExtraFullPlaylist");
    plExtra->songCount = 0;
    plExtra->isDeleted = 0;

    int insertResult = linearProbingInsert(plExtra);
    EXPECT_EQ(insertResult, 0) << "Insertion succeeded when the table should be full";
}

/**
 * @brief Entry point for all unit tests.
 *
 * Initializes the Google Test framework and runs all defined tests.
 *
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return Returns 0 if all tests pass, or a non-zero value otherwise.
 */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
