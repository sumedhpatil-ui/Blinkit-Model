#ifndef DATABASE_H
#define DATABASE_H

#include "avl.h"

typedef struct Database {
    AVLNode *customerRoot;
    AVLNode *riderRoot;
    AVLNode *storeRoot;
    AVLNode *orderRoot;
} Database;

// -------- INITIALIZATION FUNCTION --------
void initDatabase(Database *db);

#endif