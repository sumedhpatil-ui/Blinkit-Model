#ifndef RIDER_SERVICE_H
#define RIDER_SERVICE_H

#include "../Models/rider.h"
#include "../Models/database.h"
#include "store.h"
#include "order.h"
#include "customer.h"

// -------- BASIC --------
void addRider(Database *db);
Rider* getRider(Database *db, int id);
void deleteRider(Database *db, int id);
void displayRiders(AVLNode *root);

// -------- ASSIGNMENT LOGIC --------
void assignRiderToStore(Database *db, Rider *r);

// -------- ADVANCED --------
void displayRidersByEarnings(Database *db);
void displayRidersByOrders(Database *db);
void displayRidersByPincode(Database *db, int pincode);

// -------- HELPERS --------
float getLast3MonthsEarnings(Rider *r);

#endif