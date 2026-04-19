#ifndef CUSTOMER_SERVICE_H
#define CUSTOMER_SERVICE_H

#include "../Models/customer.h"
#include "../Models/database.h"
#include "store.h"
#include "order.h"
#include "rider.h"


// -------- BASIC OPERATIONS --------
void addCustomer(Database *db);
Customer* getCustomer(Database *db, int id);
void updateCustomer(Database *db, int id);
void deleteCustomer(Database *db, int id);

// -------- DISPLAY --------
void displayCustomers(AVLNode *root);

// -------- ADVANCED --------
void displayCustomersByPincode(AVLNode *root, int pincode);
void displayCustomersByExpense(Database *db);

// -------- RANGE SEARCH --------
void rangeSearchCustomers(AVLNode *root, int low, int high);

// -------- HELPER --------
float calculateCustomerExpense(Customer *c);

#endif