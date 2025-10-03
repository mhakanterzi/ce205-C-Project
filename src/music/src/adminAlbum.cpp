/**
 * @file adminAlbum.cpp
 * @brief Implements a basic B+ Tree structure for managing music albums.
 *
 * This file includes the creation, insertion, search, deletion, and printing
 * functionalities for a B+ Tree data structure. The B+ Tree is used to manage
 * music albums in a structured and efficient way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/music.h"

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#define delay(ms) Sleep(ms) /**< Delay macro for cross-platform compatibility. */
#else
#include <unistd.h>
#endif

 /**
  * @brief Root of the B+ Tree for albums.
  */
BPTreeNode* albumBPTreeRoot = nullptr;

/**
 * @brief Creates a new B+ Tree node.
 *
 * Allocates memory for a new node and initializes it with default values.
 *
 * @return Pointer to the newly created B+ Tree node.
 */
BPTreeNode* createBPTreeNode() {
    BPTreeNode* node = (BPTreeNode*)malloc(sizeof(BPTreeNode));
    node->count = 0;
    node->isLeaf = 1;
    for (int i = 0; i < BP_ORDER + 1; i++) {
        node->children[i] = NULL;
    }
    for (int i = 0; i < BP_ORDER; i++) {
        strcpy(node->keys[i], "");
    }
    return node;
}

/**
 * @brief Inserts a new album into the B+ Tree.
 *
 * Adds a new album name into the correct position in the B+ Tree.
 * If the tree is empty, a root node is created.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param albumName The name of the album to insert.
 */
void bptInsertAlbum(BPTreeNode** root, const char* albumName) {
    if (*root == NULL) {
        *root = createBPTreeNode();
        strcpy((*root)->keys[0], albumName);
        (*root)->count = 1;
        return;
    }
    BPTreeNode* r = *root;
    int i = r->count - 1;
    while (i >= 0 && strcmp(albumName, r->keys[i]) < 0) {
        strcpy(r->keys[i + 1], r->keys[i]);
        i--;
    }
    strcpy(r->keys[i + 1], albumName);
    r->count++;
}

/**
 * @brief Searches for an album in the B+ Tree.
 *
 * Checks if the specified album name exists in the B+ Tree.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param albumName The name of the album to search for.
 * @return 1 if the album is found, 0 otherwise.
 */
int bptSearchAlbum(BPTreeNode* root, const char* albumName) {
    if (!root) return 0;
    for (int i = 0; i < root->count; i++) {
        if (strcmp(root->keys[i], albumName) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Deletes an album from the B+ Tree.
 *
 * Removes the specified album name from the B+ Tree, shifting keys to maintain order.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param albumName The name of the album to delete.
 * @return 1 if the album is successfully deleted, 0 otherwise.
 */
int bptDeleteAlbum(BPTreeNode* root, const char* albumName) {
    if (!root) return 0;
    for (int i = 0; i < root->count; i++) {
        if (strcmp(root->keys[i], albumName) == 0) {
            for (int j = i; j < root->count - 1; j++) {
                strcpy(root->keys[j], root->keys[j + 1]);
            }
            strcpy(root->keys[root->count - 1], "");
            root->count--;
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Prints the B+ Tree structure.
 *
 * Recursively prints all levels of the B+ Tree, including keys at each node.
 *
 * @param root Pointer to the root of the B+ Tree.
 * @param level Current level of the tree (used for recursive calls).
 */
void printBPTree(BPTreeNode* root, int level) {
    if (!root) return;
    printf("Level %d | ", level);
    for (int i = 0; i < root->count; i++) {
        printf("[%s] ", root->keys[i]);
    }
    printf("\n");
    if (!root->isLeaf) {
        for (int i = 0; i <= root->count; i++) {
            printBPTree(root->children[i], level + 1);
        }
    }
}
