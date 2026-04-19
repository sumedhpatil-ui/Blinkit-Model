#include <stdio.h>
#include <stdlib.h>

#include "customer.h"

// ---------------- ADD CUSTOMER ----------------
void addCustomer(Database *db) {
    Customer *c = (Customer*) malloc(sizeof(Customer));

    printf("Enter ID: ");
    scanf("%d", &c->id);

    if (search(db->customerRoot, c->id) != NULL) {
        printf("Customer already exists!\n");
        free(c);
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", c->name);

    printf("Enter Aadhaar: ");
    scanf("%s", c->aadhaar);

    printf("Enter Address: ");
    scanf(" %[^\n]", c->address);

    printf("Enter Pincode: ");
    scanf("%d", &c->pincode);

    printf("Enter Contact: ");
    scanf("%s", c->contact);

    printf("Enter Balance: ");
    scanf("%f", &c->balance);

    // 🔥 REQUIRED
    c->pendingOrders = NULL;
    c->completedOrders = NULL;

    db->customerRoot = insert(db->customerRoot, c->id, c);

    printf("Customer added successfully!\n");
}

// ---------------- GET CUSTOMER ----------------
Customer* getCustomer(Database *db, int id) {
    return (Customer*) search(db->customerRoot, id);
}

// ---------------- UPDATE CUSTOMER ----------------
void updateCustomer(Database *db, int id) {
    Customer *c = getCustomer(db, id);

    if (!c) {
        printf("Customer not found!\n");
        return;
    }

    printf("Update Name: ");
    scanf(" %[^\n]", c->name);

    printf("Update Address: ");
    scanf(" %[^\n]", c->address);

    printf("Update Contact: ");
    scanf("%s", c->contact);

    printf("Update Balance: ");
    scanf("%f", &c->balance);

    printf("Customer updated!\n");
}

// ---------------- DELETE CUSTOMER ----------------
void deleteCustomer(Database *db, int id) {
    if (search(db->customerRoot, id) == NULL) {
        printf("Customer not found!\n");
        return;
    }

    db->customerRoot = deleteNode(db->customerRoot, id);
    printf("Customer deleted!\n");
}

// ---------------- DISPLAY ALL ----------------
void displayCustomers(AVLNode *root) {
    if (!root) return;

    displayCustomers(root->left);

    Customer *c = (Customer*) root->data;

    printf("\nID: %d | Name: %s | Balance: %.2f\n",
           c->id, c->name, c->balance);

    displayCustomers(root->right);
}

// ---------------- DISPLAY BY PINCODE ----------------
void displayCustomersByPincode(AVLNode *root, int pincode) {
    if (!root) return;

    displayCustomersByPincode(root->left, pincode);

    Customer *c = (Customer*) root->data;
    if (c->pincode == pincode) {
        printf("\nID: %d | Name: %s\n", c->id, c->name);
    }

    displayCustomersByPincode(root->right, pincode);
}

// ---------------- CALCULATE EXPENSE ----------------
float calculateCustomerExpense(Customer *c) {
    if (!c || !c->completedOrders) return 0;

    float total = 0;

    AVLNode *stack[100];
    int top = -1;
    AVLNode *curr = c->completedOrders;

    while (curr || top != -1) {
        while (curr) {
            stack[++top] = curr;
            curr = curr->left;
        }

        curr = stack[top--];

        Order *o = (Order*) curr->data;
        total += o->total_amount;

        curr = curr->right;
    }

    return total;
}

// ---------------- DISPLAY BY EXPENSE ----------------
void displayCustomersByExpense(Database *db) {
    // Simple traversal (you can improve with array sorting later)
    printf("\nCustomer Expenses:\n");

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
        float expense = calculateCustomerExpense(c);

        printf("ID: %d | Expense: %.2f\n", c->id, expense);

        curr = curr->right;
    }
}

// ---------------- RANGE SEARCH ----------------
void rangeSearchCustomers(AVLNode *root, int low, int high) {
    if (!root) return;

    if (low < root->key)
        rangeSearchCustomers(root->left, low, high);

    if (root->key >= low && root->key <= high) {
        Customer *c = (Customer*) root->data;
        printf("\nID: %d | Name: %s\n", c->id, c->name);
    }

    if (high > root->key)
        rangeSearchCustomers(root->right, low, high);
}