/**
 * @file authentication.cpp
 * @brief Implements Huffman encoding for data compression and user authentication.
 *
 * This file provides functions to build a Huffman tree, encode data, and perform
 * operations like saving and verifying users with Huffman-compressed passwords.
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
  * @brief Creates a new Huffman tree node.
  *
  * @param character The character represented by the node.
  * @param frequency The frequency of the character.
  * @return Pointer to the newly created node.
  */
MinHeapNode* createNode(unsigned char character, int frequency) {
    MinHeapNode* node = (MinHeapNode*)malloc(sizeof(MinHeapNode));
    node->character = character;
    node->frequency = frequency;
    node->left = node->right = NULL;
    return node;
}

/**
 * @brief Creates a min-heap with a specified capacity.
 *
 * @param capacity The maximum number of nodes the heap can hold.
 * @return Pointer to the newly created min-heap.
 */
MinHeap* createMinHeap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (MinHeapNode**)malloc(heap->capacity * sizeof(MinHeapNode*));
    return heap;
}

/**
 * @brief Swaps two nodes in the heap.
 *
 * @param a Pointer to the first node.
 * @param b Pointer to the second node.
 */
void swapNodes(MinHeapNode** a, MinHeapNode** b) {
    MinHeapNode* t = *a;
    *a = *b;
    *b = t;
}

/**
 * @brief Maintains the min-heap property for the given index.
 *
 * Ensures the subtree rooted at the specified index satisfies the heap property.
 *
 * @param heap Pointer to the min-heap.
 * @param idx Index of the node to heapify.
 */
void minHeapify(MinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->array[left]->frequency < heap->array[smallest]->frequency)
        smallest = left;

    if (right < heap->size && heap->array[right]->frequency < heap->array[smallest]->frequency)
        smallest = right;

    if (smallest != idx) {
        swapNodes(&heap->array[smallest], &heap->array[idx]);
        minHeapify(heap, smallest);
    }
}

/**
 * @brief Extracts the minimum frequency node from the heap.
 *
 * @param heap Pointer to the min-heap.
 * @return Pointer to the node with the smallest frequency.
 */
MinHeapNode* extractMin(MinHeap* heap) {
    MinHeapNode* temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    minHeapify(heap, 0);
    return temp;
}

/**
 * @brief Inserts a node into the min-heap.
 *
 * Maintains the min-heap property after insertion.
 *
 * @param heap Pointer to the min-heap.
 * @param node Node to insert into the heap.
 */
void insertMinHeap(MinHeap* heap, MinHeapNode* node) {
    heap->size++;
    int i = heap->size - 1;

    while (i && node->frequency < heap->array[(i - 1) / 2]->frequency) {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->array[i] = node;
}

/**
 * @brief Builds a min-heap from the given array.
 *
 * @param heap Pointer to the min-heap.
 */
void buildMinHeap(MinHeap* heap) {
    int n = heap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; i--)
        minHeapify(heap, i);
}

/**
 * @brief Builds a Huffman tree from the given data and frequencies.
 *
 * Combines nodes to create a Huffman tree.
 *
 * @param data Array of characters.
 * @param freq Array of character frequencies.
 * @param size Size of the data and frequency arrays.
 * @return Pointer to the min-heap containing the Huffman tree.
 */
MinHeap* buildHuffmanTree(unsigned char* data, int* freq, int size) {
    MinHeap* heap = createMinHeap(size);
    for (int i = 0; i < size; i++)
        heap->array[i] = createNode(data[i], freq[i]);
    heap->size = size;
    buildMinHeap(heap);

    while (heap->size > 1) {
        MinHeapNode* left = extractMin(heap);
        MinHeapNode* right = extractMin(heap);

        MinHeapNode* top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        insertMinHeap(heap, top);
    }

    return heap;
}

/**
 * @brief Generates Huffman codes for characters based on the Huffman tree.
 *
 * @param root Root node of the Huffman tree.
 * @param code Temporary array to store the code being generated.
 * @param top Current depth in the tree.
 * @param codes Array to store the generated Huffman codes.
 * @param index Pointer to the index for storing codes.
 */
void generateCodes(MinHeapNode* root, char* code, int top, HuffmanCode* codes, int* index) {
    if (root->left) {
        code[top] = '0';
        generateCodes(root->left, code, top + 1, codes, index);
    }

    if (root->right) {
        code[top] = '1';
        generateCodes(root->right, code, top + 1, codes, index);
    }

    if (!root->left && !root->right) {
        code[top] = '\0';
        codes[*index].character = root->character;
        strcpy(codes[*index].code, code);
        (*index)++;
    }
}

/**
 * @brief Builds a Huffman table for encoding data.
 *
 * @param data Array of characters.
 * @param freq Array of character frequencies.
 * @param size Size of the data and frequency arrays.
 * @param codes Array to store the generated Huffman codes.
 * @param codeCount Pointer to store the number of generated codes.
 */
void buildHuffmanTable(unsigned char* data, int* freq, int size, HuffmanCode* codes, int* codeCount) {
    MinHeap* heap = buildHuffmanTree(data, freq, size);
    char code[CHAR_RANGE];
    int index = 0;
    generateCodes(heap->array[0], code, 0, codes, &index);
    *codeCount = index;
}

/**
 * @brief Encodes a string using the provided Huffman codes.
 *
 * @param input The input string to encode.
 * @param codes Array of Huffman codes.
 * @param codeCount Number of codes in the array.
 * @return Pointer to the encoded string.
 */
char* huffmanEncode(char* input, HuffmanCode* codes, int codeCount) {
    char* encoded = (char*)malloc(CHAR_RANGE * sizeof(char));
    encoded[0] = '\0';

    for (int i = 0; input[i]; i++) {
        for (int j = 0; j < codeCount; j++) {
            if (codes[j].character == input[i]) {
                strcat(encoded, codes[j].code);
                break;
            }
        }
    }
    return encoded;
}

/**
 * @brief Saves a user with a Huffman-compressed password to a file.
 *
 * @param user Pointer to the user structure to save.
 * @return 1 if successful, 0 otherwise.
 */
int saveUser(User* user) {
    unsigned char data[CHAR_RANGE] = { 0 };
    int freq[CHAR_RANGE] = { 0 };
    HuffmanCode codes[CHAR_RANGE];
    int codeCount;

    for (int i = 0; user->userPassword[i]; i++) {
        data[(int)user->userPassword[i]] = user->userPassword[i];
        freq[(int)user->userPassword[i]]++;
    }
    buildHuffmanTable(data, freq, CHAR_RANGE, codes, &codeCount);
    char* encodedPassword = huffmanEncode(user->userPassword, codes, codeCount);
    strcpy(user->userPassword, encodedPassword);
    free(encodedPassword);

    FILE* file = fopen(USERFILE, "ab");
    if (!file) return 0;
    fwrite(user, sizeof(User), 1, file);
    fclose(file);
    return 1;
}

/**
 * @brief Verifies a user's credentials with a Huffman-compressed password.
 *
 * @param username The username to verify.
 * @param password The password to verify.
 * @return 1 if the credentials are valid, 0 if invalid, -1 if an error occurs.
 */
int checkUser(const char* username, char* password) {
    unsigned char data[CHAR_RANGE] = { 0 };
    int freq[CHAR_RANGE] = { 0 };
    HuffmanCode codes[CHAR_RANGE];
    int codeCount;

    for (int i = 0; password[i]; i++) {
        data[(int)password[i]] = password[i];
        freq[(int)password[i]]++;
    }
    buildHuffmanTable(data, freq, CHAR_RANGE, codes, &codeCount);
    char* encodedPassword = huffmanEncode(password, codes, codeCount);

    FILE* file = fopen(USERFILE, "rb");
    if (!file) return -1;

    User user;
    while (fread(&user, sizeof(User), 1, file) == 1) {
        if (strcmp(username, user.userName) == 0 && strcmp(encodedPassword, user.userPassword) == 0) {
            free(encodedPassword);
            fclose(file);
            return 1;
        }
    }
    free(encodedPassword);
    fclose(file);
    return 0;
}
