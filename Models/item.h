#ifndef ITEM_H
#define ITEM_H

typedef struct Item {
    int item_id;
    char name[50];
    int quantity;
    float price;

} Item;

#endif