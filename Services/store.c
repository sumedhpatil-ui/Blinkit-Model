#include <stdio.h>
#include <stdlib.h>

#include "store.h"

// ---------------- ADD STORE ----------------
void addStore(Database *db) {
    Store *s = (Store*) malloc(sizeof(Store));

    printf("Enter Store ID: ");
    scanf("%d", &s->id);

    if (search(db->storeRoot, s->id)) {
        printf("Store already exists!\n");
        free(s);
        return;
    }

    printf("Enter Pincode: ");
    scanf("%d", &s->pincode);

    s->inventoryRoot = NULL;

    db->storeRoot = insert(db->storeRoot, s->id, s);

    printf("Store added successfully!\n");
}

// ---------------- GET STORE ----------------
Store* getStore(Database *db, int id) {
    return (Store*) search(db->storeRoot, id);
}

// ---------------- DELETE STORE ----------------
void deleteStore(Database *db, int id) {
    Store *s = getStore(db, id);

    if (!s) {
        printf("Store not found!\n");
        return;
    }

    db->storeRoot = deleteNode(db->storeRoot, id);
    printf("Store deleted!\n");
}

// ---------------- DISPLAY STORES ----------------
void displayStores(AVLNode *root) {
    if (!root) return;

    displayStores(root->left);

    Store *s = (Store*) root->data;

    printf("\nStore ID: %d | Pincode: %d\n",
           s->id, s->pincode);

    displayStores(root->right);
}

// ---------------- ADD ITEM ----------------
void addItemToStore(Store *store) {
    Item *item = (Item*) malloc(sizeof(Item));

    printf("Enter Item ID: ");
    scanf("%d", &item->item_id);

    if (search(store->inventoryRoot, item->item_id)) {
        printf("Item already exists!\n");
        free(item);
        return;
    }

    printf("Enter Item Name: ");
    scanf(" %[^\n]", item->name);

    printf("Enter Quantity: ");
    scanf("%d", &item->quantity);

    store->inventoryRoot = insert(store->inventoryRoot,
                                  item->item_id,
                                  item);

    printf("Item added successfully!\n");
}

// ---------------- UPDATE ITEM ----------------
void updateItemInStore(Store *store, int item_id) {
    Item *item = (Item*) search(store->inventoryRoot, item_id);

    if (!item) {
        printf("Item not found!\n");
        return;
    }

    printf("Enter new quantity: ");
    scanf("%d", &item->quantity);

    printf("Item updated!\n");
}

// ---------------- DELETE ITEM ----------------
void deleteItemFromStore(Store *store, int item_id) {
    if (!search(store->inventoryRoot, item_id)) {
        printf("Item not found!\n");
        return;
    }

    store->inventoryRoot =
        deleteNode(store->inventoryRoot, item_id);

    printf("Item deleted!\n");
}

// ---------------- DISPLAY INVENTORY ----------------
void displayInventory(AVLNode *root) {
    if (!root) return;

    displayInventory(root->left);

    Item *item = (Item*) root->data;

    printf("Item ID: %d | Name: %s | Qty: %d\n",
           item->item_id, item->name, item->quantity);

    displayInventory(root->right);
}