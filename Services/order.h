#ifndef ORDER_SERVICE_H
#define ORDER_SERVICE_H

#include "../Models/order.h"
#include "../Models/database.h"
#include "rider.h"
#include "store.h"
#include "customer.h"

// -------- CORE --------
void placeOrder(Database *db);
void deliverOrder(Database *db, int order_id);

// -------- HELPERS --------
Store* findStore(Database *db, int pincode);
Rider* findAvailableRider(Database *db, int store_id);
Item* findItem(Store *store, int item_id);

#endif