// This program is used to order food online by displaying a menu and allowing customers to select items and quantities 
   It calculates the total bill and displays the estimated delivery time. //
       

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 5

struct MenuItem {
    int id;
    char name[50];
    float price;
};

struct Order {
    int item_id;
    int quantity;
};

void displayMenu(struct MenuItem menu[], int size) {
    printf("========= MENU =========\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("========================\n");
}

float placeOrder(struct MenuItem menu[], int size, struct Order orders[], int *orderCount) {
    int item_id, qty;
    float total = 0.0;
    char more;

    do {
        printf("Enter item ID to order: ");
        scanf("%d", &item_id);
        printf("Enter quantity: ");
        scanf("%d", &qty);

        int found = 0;
        for (int i = 0; i < size; i++) {
            if (menu[i].id == item_id) {
                orders[*orderCount].item_id = item_id;
                orders[*orderCount].quantity = qty;
                total += menu[i].price * qty;
                (*orderCount)++;
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Invalid item ID. Try again.\n");
        }

        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &more);
    } while (more == 'y' || more == 'Y');

    return total;
}

int getDeliveryTime() {
    // Random delivery time between 20 and 60 minutes
    srand(time(NULL));
    return 20 + rand() % 41;
}

void printBill(struct MenuItem menu[], struct Order orders[], int orderCount, float total, int deliveryTime) {
    printf("\n========= BILL =========\n");
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (menu[j].id == orders[i].item_id) {
                printf("%s x %d = $%.2f\n", menu[j].name, orders[i].quantity, menu[j].price * orders[i].quantity);
            }
        }
    }
    printf("Total Amount: $%.2f\n", total);
    printf("Estimated Delivery Time: %d minutes\n", deliveryTime);
    printf("========================\n");
}

int main() {
        {1, "Burger", 5.99},
        {2, "Pizza", 8.49},
        {3, "Pasta", 6.75},
        {4, "Salad", 4.25},
        {5, "Soda", 1.50}
    };

    struct Order orders[20];
    int orderCount = 0;
    float total = 0.0;
    int deliveryTime;

    displayMenu(menu, MAX_ITEMS);
    total = placeOrder(menu, MAX_ITEMS, orders, &orderCount);
    deliveryTime = getDeliveryTime();
    printBill(menu, orders, orderCount, total, deliveryTime);

    return 0;
}
