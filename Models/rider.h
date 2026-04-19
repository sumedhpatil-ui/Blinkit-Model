#ifndef RIDER_H
#define RIDER_H

typedef struct Rider {
    int id;
    char name[50];
    char contact[15];
    int pincode;

    int store_id;
    int isAvailable;

    float earnings[12];
    int completedOrders;

} Rider;

#endif