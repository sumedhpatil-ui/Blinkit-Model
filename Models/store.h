#ifndef STORE_H
#define STORE_H

#include "avl.h"

typedef struct Store {
    int id;             
    int pincode;

    AVLNode *inventoryRoot;   

} Store;

#endif