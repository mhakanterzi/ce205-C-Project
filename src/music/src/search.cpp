/**
 * @file search.cpp
 * @brief Implements queue operations, KMP string search, and bucket management.
 *
 * This file includes functionalities to manage a queue for songs, perform
 * KMP string search for patterns, and organize genres using buckets.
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
  * @brief Initializes the queue.
  *
  * Sets the front and rear pointers of the queue to -1, indicating an empty queue.
  *
  * @param q Pointer to the queue to initialize.
  */
void initQueue(Queue* q) {
    q->front = q->rear = -1;
}

/**
 * @brief Checks if the queue is empty.
 *
 * @param q Pointer to the queue.
 * @return 1 if the queue is empty, 0 otherwise.
 */
int isEmpty(Queue* q) {
    return q->front == -1;
}

/**
 * @brief Checks if the queue is full.
 *
 * @param q Pointer to the queue.
 * @return 1 if the queue is full, 0 otherwise.
 */
int isFull(Queue* q) {
    return q->rear == MAX - 1;
}

/**
 * @brief Adds a song to the queue.
 *
 * Enqueues a song at the rear of the queue if it is not full.
 *
 * @param q Pointer to the queue.
 * @param song The song to enqueue.
 */
void enqueue(Queue* q, Songs song) {
    if (isFull(q)) {
        printf("Queue is full!\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    q->songs[q->rear] = song;
}

/**
 * @brief Removes a song from the queue.
 *
 * Dequeues a song from the front of the queue if it is not empty.
 *
 * @param q Pointer to the queue.
 * @return The dequeued song.
 */
Songs dequeue(Queue* q) {
    Songs song = {};
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return song;
    }
    song = q->songs[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }
    else {
        q->front++;
    }
    return song;
}

/**
 * @brief Computes the prefix table (LPS array) for the KMP algorithm.
 *
 * The prefix table is used to determine the next comparison index in case of a mismatch.
 *
 * @param pattern The pattern to search for.
 * @param lps Array to store the computed prefix table.
 */
void computePrefixTable(char* pattern, int* lps) {
    int len = strlen(pattern);
    int j = 0;
    lps[0] = 0;
    for (int i = 1; i < len; i++) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = lps[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        lps[i] = j;
    }
}

/**
 * @brief Searches for a pattern in a text using the KMP algorithm.
 *
 * @param text The text to search within.
 * @param pattern The pattern to search for.
 * @return The starting index of the pattern in the text, or -1 if not found.
 */
int KMPsearch(char* text, char* pattern) {
    int m = strlen(text);
    int n = strlen(pattern);
    int* lps = (int*)malloc(n * sizeof(int));
    if (!lps) {
        printf("Memory allocation failed\n");
        return -1;
    }
    computePrefixTable(pattern, lps);

    int j = 0;
    for (int i = 0; i < m; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = lps[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == n) {
            free(lps);
            return i - n + 1;
        }
    }
    free(lps);
    return -1;
}

/**
 * @brief Initializes the bucket array.
 *
 * Sets the count of each bucket to 0.
 *
 * @param buckets Array of buckets to initialize.
 */
void initBuckets(Bucket buckets[]) {
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].count = 0;
    }
}

/**
 * @brief Computes the bucket index for a genre name.
 *
 * Uses the first letter of the genre name to determine the bucket index.
 *
 * @param genreName The name of the genre.
 * @return The index of the bucket.
 */
int getBucketIndex(char* genreName) {
    return (genreName[0] - 'A') % BUCKET_SIZE;
}

/**
 * @brief Inserts a genre into the appropriate bucket.
 *
 * Adds the genre to the bucket corresponding to its index. If the bucket is full,
 * the genre is not added.
 *
 * @param buckets Array of buckets.
 * @param genre The genre to insert.
 */
void insertGenre(Bucket buckets[], Genre genre) {
    int index = getBucketIndex(genre.genreName);
    if (index < 0 || index >= BUCKET_SIZE) {
        return;
    }
    if (buckets[index].count < 100) {
        buckets[index].genres[buckets[index].count++] = genre;
    }
}
