#include "database.h"

void initDatabase(Database *db) {
    db->customerRoot = NULL;
    db->riderRoot = NULL;
    db->storeRoot = NULL;
    db->orderRoot = NULL;
}