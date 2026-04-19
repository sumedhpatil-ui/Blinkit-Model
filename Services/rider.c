#include <stdio.h>
#include <stdlib.h>

#include "rider.h"

// ---------------- ADD RIDER ----------------
void addRider(Database *db) {
    Rider *r = (Rider*) malloc(sizeof(Rider));

    printf("Enter Rider ID: ");
    scanf("%d", &r->id);

    if (search(db->riderRoot, r->id)) {
        printf("Rider already exists!\n");
        free(r);
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", r->name);

    printf("Enter Contact: ");
    scanf("%s", r->contact);

    printf("Enter Pincode: ");
    scanf("%d", &r->pincode);

    r->isAvailable = 1;
    r->completedOrders = 0;

    // Initialize earnings
    for (int i = 0; i < 12; i++)
        r->earnings[i] = 0;

    // Assign nearest store
    assignRiderToStore(db, r);

    db->riderRoot = insert(db->riderRoot, r->id, r);

    printf("Rider added successfully!\n");
}

// ---------------- GET RIDER ----------------
Rider* getRider(Database *db, int id) {
    return (Rider*) search(db->riderRoot, id);
}

// ---------------- DELETE RIDER ----------------
void deleteRider(Database *db, int id) {
    Rider *r = getRider(db, id);

    if (!r) {
        printf("Rider not found!\n");
        return;
    }

    if (!r->isAvailable) {
        printf("Cannot delete busy rider!\n");
        return;
    }

    db->riderRoot = deleteNode(db->riderRoot, id);
    printf("Rider deleted!\n");
}

// ---------------- DISPLAY RIDERS ----------------
void displayRiders(AVLNode *root) {
    if (!root) return;

    displayRiders(root->left);

    Rider *r = (Rider*) root->data;
    printf("\nID: %d | Name: %s | Orders: %d\n",
           r->id, r->name, r->completedOrders);

    displayRiders(root->right);
}

// ---------------- ASSIGN STORE ----------------
void assignRiderToStore(Database *db, Rider *r) {
    // Simplified: assign same pincode store

    AVLNode *curr = db->storeRoot;

    while (curr) {
        Store *s = (Store*) curr->data;

        if (s->pincode == r->pincode) {
            r->store_id = s->id;
            return;
        }

        if (r->pincode < s->pincode)
            curr = curr->left;
        else
            curr = curr->right;
    }

    r->store_id = -1; // no store found
}

// ---------------- LAST 3 MONTHS EARNINGS ----------------
float getLast3MonthsEarnings(Rider *r) {
    return r->earnings[9] + r->earnings[10] + r->earnings[11];
}

// ---------------- DISPLAY BY EARNINGS ----------------
void displayRidersByEarnings(Database *db) {
    printf("\nRider Earnings:\n");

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
        float earn = getLast3MonthsEarnings(r);

        printf("ID: %d | Earnings: %.2f\n", r->id, earn);

        curr = curr->right;
    }
}

// ---------------- DISPLAY BY ORDERS ----------------
void displayRidersByOrders(Database *db) {
    printf("\nRiders by Orders:\n");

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

        printf("ID: %d | Orders: %d\n",
               r->id, r->completedOrders);

        curr = curr->right;
    }
}

// ---------------- DISPLAY BY PINCODE ----------------
void displayRidersByPincode(Database *db, int pincode) {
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

        if (r->pincode == pincode) {
            printf("ID: %d | Earnings: %.2f\n",
                   r->id, getLast3MonthsEarnings(r));
        }

        curr = curr->right;
    }
}