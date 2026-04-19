#ifndef AVL_H
#define AVL_H

#include <stdio.h>
#include <stdlib.h>

typedef struct AVLNode {
    int key;
    void *data;

    struct AVLNode *left;
    struct AVLNode *right;

    int height;
} AVLNode;

// -------- FUNCTIONS --------
AVLNode* createNode(int key, void *data);
int getHeight(AVLNode *node);
int getBalance(AVLNode *node);

AVLNode* rightRotate(AVLNode *y);
AVLNode* leftRotate(AVLNode *x);

AVLNode* insert(AVLNode *root, int key, void *data);
void* search(AVLNode *root, int key);
AVLNode* deleteNode(AVLNode *root, int key);

void inorder(AVLNode *root);

#endif