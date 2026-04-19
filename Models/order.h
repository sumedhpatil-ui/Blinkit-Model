#ifndef ORDER_H
#define ORDER_H

typedef struct Order {
    int order_id;

    int customer_id;
    int rider_id;
    int store_id;

    int item_id;
    int quantity;

    float total_amount;

    int status;   // 0 = pending, 1 = completed

} Order;

#endif