#ifndef STORE_SERVICE_H
#define STORE_SERVICE_H

#include "../Models/store.h"
#include "../Models/database.h"
#include "../Models/item.h"

// -------- STORE --------
void addStore(Database *db);
Store* getStore(Database *db, int id);
void deleteStore(Database *db, int id);
void displayStores(AVLNode *root);

// -------- INVENTORY --------
void addItemToStore(Store *store);
void updateItemInStore(Store *store, int item_id);
void deleteItemFromStore(Store *store, int item_id);
void displayInventory(AVLNode *root);

#endif