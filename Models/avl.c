#include "avl.h"

// ---------------- HEIGHT ----------------
int getHeight(AVLNode *node) {
    if (node == NULL) return 0;
    return node->height;
}

// ---------------- MAX ----------------
int max(int a, int b) {
    return (a > b) ? a : b;
}

// ---------------- CREATE NODE ----------------
AVLNode* createNode(int key, void *data) {
    AVLNode *node = (AVLNode*) malloc(sizeof(AVLNode));

    node->key = key;
    node->data = data;

    node->left = NULL;
    node->right = NULL;

    node->height = 1;

    return node;
}

// ---------------- BALANCE ----------------
int getBalance(AVLNode *node) {
    if (node == NULL) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// ---------------- RIGHT ROTATION ----------------
AVLNode* rightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// ---------------- LEFT ROTATION ----------------
AVLNode* leftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// ---------------- INSERT ----------------
AVLNode* insert(AVLNode *root, int key, void *data) {
    if (root == NULL)
        return createNode(key, data);

    if (key < root->key)
        root->left = insert(root->left, key, data);
    else if (key > root->key)
        root->right = insert(root->right, key, data);
    else
        return root; // duplicate not allowed

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    // LL
    if (balance > 1 && key < root->left->key)
        return rightRotate(root);

    // RR
    if (balance < -1 && key > root->right->key)
        return leftRotate(root);

    // LR
    if (balance > 1 && key > root->left->key) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if (balance < -1 && key < root->right->key) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------------- SEARCH ----------------
void* search(AVLNode *root, int key) {
    if (root == NULL)
        return NULL;

    if (key == root->key)
        return root->data;

    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}

// ---------------- FIND MIN ----------------
AVLNode* findMin(AVLNode *node) {
    AVLNode *current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// ---------------- DELETE ----------------
AVLNode* deleteNode(AVLNode *root, int key) {
    if (root == NULL)
        return root;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        // one or zero child
        if (root->left == NULL || root->right == NULL) {
            AVLNode *temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else {
                *root = *temp;
            }

            free(temp);
        } else {
            AVLNode *temp = findMin(root->right);

            root->key = temp->key;
            root->data = temp->data;

            root->right = deleteNode(root->right, temp->key);
        }
    }

    if (root == NULL)
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    // LL
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------------- INORDER ----------------
void inorder(AVLNode *root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}