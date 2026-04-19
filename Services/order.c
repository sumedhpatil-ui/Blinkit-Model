#include <stdio.h>
#include <stdlib.h>

#include "order.h"

// ---------------- FIND STORE ----------------
Store* findStore(Database *db, int pincode) {
    AVLNode *curr = db->storeRoot;

    while (curr) {
        Store *s = (Store*) curr->data;

        if (s->pincode == pincode)
            return s;

        if (pincode < s->pincode)
            curr = curr->left;
        else
            curr = curr->right;
    }

    return NULL;
}

// ---------------- FIND RIDER ----------------
Rider* findAvailableRider(Database *db, int store_id) {
    AVLNode *stack[100];
    int top = -1;
    AVLNode *curr = db->riderRoot;

    while (curr || top != -1) {
        while (curr) {
            stack[++top] = curr;
            curr = curr->left;
        }

        curr = stack[top--];

        Rider *r = (Rider*) curr->data;

        if (r->store_id == store_id && r->isAvailable)
            return r;

        curr = curr->right;
    }

    return NULL;
}

// ---------------- FIND ITEM ----------------
Item* findItem(Store *store, int item_id) {
    return (Item*) search(store->inventoryRoot, item_id);
}

// ---------------- PLACE ORDER ----------------
void placeOrder(Database *db) {
    int customer_id, item_id, quantity;

    printf("Enter Customer ID: ");
    scanf("%d", &customer_id);

    Customer *c = (Customer*) search(db->customerRoot, customer_id);
    if (!c) {
        printf("Customer not found!\n");
        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &item_id);

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    Store *store = findStore(db, c->pincode);
    if (!store) {
        printf("No store available!\n");
        return;
    }

    Item *item = findItem(store, item_id);
    if (!item || item->quantity < quantity) {
        printf("Item not available!\n");
        return;
    }

    Rider *r = findAvailableRider(db, store->id);
    if (!r) {
        printf("No rider available!\n");
        return;
    }

    // Create order
    Order *o = (Order*) malloc(sizeof(Order));

    static int orderCounter = 1000;
    o->order_id = orderCounter++;

    o->customer_id = customer_id;
    o->rider_id = r->id;
    o->store_id = store->id;
    o->item_id = item_id;
    o->quantity = quantity;

    o->total_amount = quantity * 100; // simplified pricing
    o->status = 0;

    // Update inventory
    item->quantity -= quantity;

    // Assign rider
    r->isAvailable = 0;

    // Add to customer pending orders
    c->pendingOrders = insert(c->pendingOrders, o->order_id, o);

    printf("Order placed successfully! Order ID: %d\n", o->order_id);
}

// ---------------- DELIVER ORDER ----------------
void deliverOrder(Database *db, int order_id) {
    AVLNode *stack[100];
    int top = -1;
    AVLNode *curr = db->customerRoot;

    while (curr || top != -1) {
        while (curr) {
            stack[++top] = curr;
            curr = curr->left;
        }

        curr = stack[top--];

        Customer *c = (Customer*) curr->data;

        Order *o = (Order*) search(c->pendingOrders, order_id);

        if (o) {
            // Remove from pending
            c->pendingOrders = deleteNode(c->pendingOrders, order_id);

            // Add to completed
            o->status = 1;
            c->completedOrders = insert(c->completedOrders, order_id, o);

            // Update rider
            Rider *r = (Rider*) search(db->riderRoot, o->rider_id);

            if (r) {
                r->isAvailable = 1;
                r->completedOrders++;

                float earning = 0.1 * o->total_amount;
                r->earnings[11] += earning;
            }

            printf("Order delivered successfully!\n");
            return;
        }

        curr = curr->right;
    }

    printf("Order not found!\n");
}