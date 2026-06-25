#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { BUY, SELL } OrderType;

// Standard order node
typedef struct Order {
    int order_id;
    char symbol[10];
    OrderType type;
    double price;
    int quantity;
    struct Order* next;
} Order;

// Order book queues
Order* buy_head = NULL;
Order* sell_head = NULL;

Order* create_order(int id, const char* sym, OrderType type, double price, int qty) {
    Order* new_order = (Order*)malloc(sizeof(Order));
    new_order->order_id = id;
    strcpy(new_order->symbol, sym);
    new_order->type = type;
    new_order->price = price;
    new_order->quantity = qty;
    new_order->next = NULL;
    return new_order;
}

// Order insertion sorting (Highest price first for Bids, Lowest price first for Asks)
void insert_order(Order** head, Order* new_order, int desc) {
    if (*head == NULL || (desc && new_order->price > (*head)->price) || (!desc && new_order->price < (*head)->price)) {
        new_order->next = *head;
        *head = new_order;
        return;
    }
    Order* curr = *head;
    while (curr->next != NULL && ((desc && curr->next->price >= new_order->price) || (!desc && curr->next->price <= new_order->price))) {
        curr = curr->next;
    }
    new_order->next = curr->next;
    curr->next = new_order;
}

// Core execution engine
void match_orders() {
    while (buy_head != NULL && sell_head != NULL) {
        // Condition for transaction: Bid >= Ask
        if (buy_head->price >= sell_head->price) {
            int trade_qty = (buy_head->quantity < sell_head->quantity) ? buy_head->quantity : sell_head->quantity;
            double trade_price = sell_head->price; // Price determined by the resting limit order

            printf("[TRADE] Order #%d matches #%d | %d shares @ $%.2f\n", 
                   buy_head->order_id, sell_head->order_id, trade_qty, trade_price);

            buy_head->quantity -= trade_qty;
            sell_head->quantity -= trade_qty;

            // Free fully filled memory blocks
            if (buy_head->quantity == 0) {
                Order* temp = buy_head;
                buy_head = buy_head->next;
                free(temp);
            }
            if (sell_head->quantity == 0) {
                Order* temp = sell_head;
                sell_head = sell_head->next;
                free(temp);
            }
        } else {
            break; 
        }
    }
}

void process_order(int id, const char* sym, OrderType type, double price, int qty) {
    Order* order = create_order(id, sym, type, price, qty);
    if (type == BUY) {
        insert_order(&buy_head, order, 1); 
    } else {
        insert_order(&sell_head, order, 0); 
    }
    match_orders();
}

int main() {
    printf("--- Mock Trading Engine Start ---\n\n");

    printf("1. Limit Sell: 100 AAPL @ $150.50\n");
    process_order(1, "AAPL", SELL, 150.50, 100);

    printf("\n2. Limit Buy: 50 AAPL @ $149.00 (Should not match)\n");
    process_order(2, "AAPL", BUY, 149.00, 50);

    printf("\n3. Limit Buy: 120 AAPL @ $151.00 (Should match 100 shares)\n");
    process_order(3, "AAPL", BUY, 151.00, 120);

    return 0;
}