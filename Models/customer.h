#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "avl.h"

typedef struct Customer {
    int id;                     // Blinkit Account ID (KEY)
    char name[50];
    char aadhaar[20];
    char address[100];
    int pincode;
    char contact[15];
    float balance;

    
    AVLNode *pendingOrders;     
    AVLNode *completedOrders;   

} Customer;

#endif