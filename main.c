#include <stdio.h>

#include "Models/database.h"

#include "Services/customer.h"
#include "Services/rider.h"
#include "Services/store.h"
#include "Services/order.h"

int main() {
    Database db;
    initDatabase(&db);

    int choice;

    while (1) {
        printf("\n========== BLINKIT SYSTEM ==========\n");
        printf("1. Add Customer\n");
        printf("2. Display Customers\n");
        printf("3. Add Rider\n");
        printf("4. Display Riders\n");
        printf("5. Add Store\n");
        printf("6. Display Stores\n");
        printf("7. Add Item to Store\n");
        printf("8. Display Store Inventory\n");
        printf("9. Place Order\n");
        printf("10. Deliver Order\n");
        printf("11. Range Search Customers\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        int id, store_id, item_id, low, high;

        switch (choice) {

        // ---------------- CUSTOMER ----------------
        case 1:
            addCustomer(&db);
            break;

        case 2:
            displayCustomers(db.customerRoot);
            break;

        // ---------------- RIDER ----------------
        case 3:
            addRider(&db);
            break;

        case 4:
            displayRiders(db.riderRoot);
            break;

        // ---------------- STORE ----------------
        case 5:
            addStore(&db);
            break;

        case 6:
            displayStores(db.storeRoot);
            break;

        case 7:
            printf("Enter Store ID: ");
            scanf("%d", &store_id);

            {
                Store *s = getStore(&db, store_id);
                if (s)
                    addItemToStore(s);
                else
                    printf("Store not found!\n");
            }
            break;

        case 8:
            printf("Enter Store ID: ");
            scanf("%d", &store_id);

            {
                Store *s = getStore(&db, store_id);
                if (s)
                    displayInventory(s->inventoryRoot);
                else
                    printf("Store not found!\n");
            }
            break;

        // ---------------- ORDER ----------------
        case 9:
            placeOrder(&db);
            break;

        case 10:
            printf("Enter Order ID: ");
            scanf("%d", &id);
            deliverOrder(&db, id);
            break;

        // ---------------- RANGE SEARCH ----------------
        case 11:
            printf("Enter range (low high): ");
            scanf("%d %d", &low, &high);
            rangeSearchCustomers(db.customerRoot, low, high);
            break;

        default:
            printf("Invalid choice!\n");
        }
    }

    printf("Exiting...\n");
    return 0;
}