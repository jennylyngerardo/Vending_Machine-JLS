#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 15
#define MAX_NAME 50

typedef struct {

    char store[MAX_NAME];
    char name[MAX_NAME];
    float price;
    int stock;

} Product;

/* REQUIRED */
int debugFlag = 0;

/* UNUSED FUNCTION (REQUIRED) */
void retainMoney() {

    int x = 5;

    x = x * 2;
    x = x - 3;

    if (x > 0) {
        x++;
    }
}

/* FUNCTION DECLARATIONS */
void initializeStockFile();
void initializeInventoryFile();
void resetSession();

int loadProducts(Product products[]);
void saveProducts(Product products[], int count);

void showProducts(Product products[], int count);
void buyProduct(Product products[], int count);

float getMoney();
void updateMoney(float money);

void addToInventory(char name[]);
void viewInventory();

void logPurchase(char name[], int qty, float total);
void viewHistory();

/* MAIN */
int main() {

    Product products[MAX_PRODUCTS];

    int count, choice;

    initializeStockFile();
    initializeInventoryFile();
    resetSession();

    count = loadProducts(products);

    do {

        printf("\n=================================================\n");
        printf("               VENDING MACHINE\n");
        printf("=================================================\n");

        printf("Current Money : PHP %.2f\n", getMoney());

        printf("-------------------------------------------------\n");

        printf("[1] View Store\n");
        printf("[2] Buy Product\n");
        printf("[3] View Inventory\n");
        printf("[4] View History\n");
        printf("[5] Exit\n");

        printf("-------------------------------------------------\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                showProducts(products, count);
                break;

            case 2:
                buyProduct(products, count);
                break;

            case 3:
                viewInventory();
                break;

            case 4:
                viewHistory();
                break;

            case 5:
                printf("\nProgram exited.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 5);

    return 0;
}

/* INIT FILES */
void initializeStockFile() {

    FILE *file = fopen("stock_original.txt", "r");

    if (file == NULL) {

        file = fopen("stock_original.txt", "w");

        fprintf(file,

            "STORE: Lizzlin's \n"
            "Drinks"
            "Coke 35.00 100\n"
            "Water 20.00 150\n"
            "Sprite 30.00 120\n"
            "Coffee 25.00 100\n"
            "Juice 28.00 150\n\n"

            "STORE: Jennie's\n"
            "Snacks"
            "Chips 25.00 120\n"
            "Chocolate 40.00 150\n"
            "Biscuit 15.00 200\n"
            "Candy 10.00 300\n"
            "Cookies 18.00 150\n\n"

            "STORE: Suraya's\n"
            "Foods"
            "Sandwich 50.00 150\n"
            "Burger 60.00 100\n"
            "Fries 35.00 200\n"
            "Hotdog 40.00 150\n"
            "Nuggets 45.00 150\n"
        );

        fclose(file);

    } else {

        fclose(file);
    }
}

void initializeInventoryFile() {

    FILE *file = fopen("inventory_original.txt", "r");

    if (file == NULL) {

        file = fopen("inventory_original.txt", "w");

        fprintf(file, "Money 500\n");

        fclose(file);

    } else {

        fclose(file);
    }
}

void resetSession() {

    FILE *src, *dest;
    char ch;

    src = fopen("stock_original.txt", "r");
    dest = fopen("stock.txt", "w");

    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    fclose(src);
    fclose(dest);

    src = fopen("inventory_original.txt", "r");
    dest = fopen("inventory.txt", "w");

    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    fclose(src);
    fclose(dest);

    FILE *h = fopen("history.txt", "w");

    if (h) {
        fclose(h);
    }
}

/* LOAD PRODUCTS */
int loadProducts(Product products[]) {

    FILE *file = fopen("stock.txt", "r");

    int count = 0;

    char line[200];
    char currentStore[MAX_NAME];

    if (!file) {
        return 0;
    }

    while (fgets(line, sizeof(line), file)) {

        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0) {
            continue;
        }

        if (strncmp(line, "STORE:", 6) == 0) {

            sscanf(line, "STORE: %[^\n]", currentStore);
        }

        else {

            sscanf(line,
                   "%s %f %d",
                   products[count].name,
                   &products[count].price,
                   &products[count].stock);

            strcpy(products[count].store,
                   currentStore);

            count++;
        }
    }

    fclose(file);

    return count;
}

/* SAVE PRODUCTS */
void saveProducts(Product products[], int count) {

    FILE *file = fopen("stock.txt", "w");

    char printed[MAX_PRODUCTS][MAX_NAME];
    int printedCount = 0;

    for (int i = 0; i < count; i++) {

        int alreadyPrinted = 0;

        for (int j = 0; j < printedCount; j++) {

            if (strcmp(printed[j],
                       products[i].store) == 0) {

                alreadyPrinted = 1;
                break;
            }
        }

        if (!alreadyPrinted) {

            fprintf(file,
                    "STORE: %s\n",
                    products[i].store);

            for (int k = 0; k < count; k++) {

                if (strcmp(products[k].store,
                           products[i].store) == 0) {

                    fprintf(file,
                            "%s %.2f %d\n",
                            products[k].name,
                            products[k].price,
                            products[k].stock);
                }
            }

            fprintf(file, "\n");

            strcpy(printed[printedCount],
                   products[i].store);

            printedCount++;
        }
    }

    fclose(file);
}

/* VIEW STORE */
/* VIEW STORE */
void showProducts(Product products[], int count) {

    char again;

    do {

        int storeChoice;

        char stores[MAX_PRODUCTS][MAX_NAME];
        int storeCount = 0;

        /* GET UNIQUE STORES */
        for (int i = 0; i < count; i++) {

            int found = 0;

            for (int j = 0; j < storeCount; j++) {

                if (strcmp(stores[j], products[i].store) == 0) {

                    found = 1;
                    break;
                }
            }

            if (!found) {

                strcpy(stores[storeCount], products[i].store);
                storeCount++;
            }
        }

        /* DISPLAY STORES */
        printf("\n=================================================\n");
        printf("                    STORES\n");
        printf("=================================================\n");

        for (int i = 0; i < storeCount; i++) {

            printf("[%d] %s\n", i + 1, stores[i]);
        }

        printf("-------------------------------------------------\n");

        printf("Choose store: ");
        scanf("%d", &storeChoice);

        if (storeChoice < 1 || storeChoice > storeCount) {

            printf("Invalid store.\n");
            return;
        }

        char selectedStore[MAX_NAME];

        strcpy(selectedStore, stores[storeChoice - 1]);

        /* DISPLAY PRODUCTS */
        printf("\n=================================================\n");
        printf("              %s PRODUCTS\n", selectedStore);
        printf("=================================================\n");

        printf("%-5s %-15s %-12s %-10s\n",
               "No.", "Product", "Price", "Stock");

        printf("-------------------------------------------------\n");

        int shown = 0;

        for (int i = 0; i < count; i++) {

            if (strcmp(products[i].store,
                       selectedStore) == 0) {

                printf("%-5d %-15s PHP %-8.2f %-10d\n",
                       shown + 1,
                       products[i].name,
                       products[i].price,
                       products[i].stock);

                shown++;
            }
        }

        printf("=================================================\n");

        /* VIEW ANOTHER STORE */
        printf("\nDo you want to view another store? (Y/N): ");
        scanf(" %c", &again);

    } while (again == 'Y' || again == 'y');
}

/* BUY PRODUCT */
void buyProduct(Product products[], int count) {

    char again;

    do {

        int storeChoice, prodChoice, qty;
        char confirm;

        float money = getMoney();
        float total;

        char stores[MAX_PRODUCTS][MAX_NAME];
        int storeCount = 0;

        for (int i = 0; i < count; i++) {

            int found = 0;

            for (int j = 0; j < storeCount; j++) {

                if (strcmp(stores[j], products[i].store) == 0) {

                    found = 1;
                    break;
                }
            }

            if (!found) {

                strcpy(stores[storeCount], products[i].store);
                storeCount++;
            }
        }

        printf("\n=================================================\n");
        printf("                SELECT STORE\n");
        printf("=================================================\n");

        for (int i = 0; i < storeCount; i++) {

            printf("[%d] %-15s\n", i + 1, stores[i]);
        }

        printf("-------------------------------------------------\n");

        printf("Enter store number: ");
        scanf("%d", &storeChoice);

        if (storeChoice < 1 || storeChoice > storeCount) {

            printf("Invalid store.\n");
            return;
        }

        char selectedStore[MAX_NAME];

        strcpy(selectedStore, stores[storeChoice - 1]);

        int indexMap[MAX_PRODUCTS];
        int shown = 0;

        printf("\n=================================================\n");
        printf("              %s PRODUCTS\n", selectedStore);
        printf("=================================================\n");

        printf("%-5s %-15s %-12s %-10s\n",
               "No.", "Product", "Price", "Stock");

        printf("-------------------------------------------------\n");

        for (int i = 0; i < count; i++) {

            if (strcmp(products[i].store,
                       selectedStore) == 0) {

                printf("%-5d %-15s PHP %-8.2f %-10d\n",
                       shown + 1,
                       products[i].name,
                       products[i].price,
                       products[i].stock);

                indexMap[shown] = i;
                shown++;
            }
        }

        printf("-------------------------------------------------\n");

        printf("Select product number: ");
        scanf("%d", &prodChoice);

        if (prodChoice < 1 || prodChoice > shown) {

            printf("Invalid product.\n");
            return;
        }

        int realIndex = indexMap[prodChoice - 1];

        printf("Enter quantity: ");
        scanf("%d", &qty);

        if (qty <= 0 || qty > products[realIndex].stock) {

            printf("Invalid quantity.\n");
            return;
        }

        total = products[realIndex].price * qty;

        if (money < total) {

            printf("Not enough money.\n");
            return;
        }

        printf("\n=================================================\n");
        printf("                 ORDER SUMMARY\n");
        printf("=================================================\n");

        printf("%-20s : %s\n",
               "Product",
               products[realIndex].name);

        printf("%-20s : PHP %.2f\n",
               "Price",
               products[realIndex].price);

        printf("%-20s : %d\n",
               "Quantity",
               qty);

        printf("%-20s : PHP %.2f\n",
               "Total Amount",
               total);

        printf("%-20s : PHP %.2f\n",
               "Current Money",
               money);

        printf("%-20s : PHP %.2f\n",
               "Remaining Balance",
               money - total);

        printf("=================================================\n");

        printf("Confirm purchase? (Y/N): ");
        scanf(" %c", &confirm);

        if (confirm == 'Y' || confirm == 'y') {

            money -= total;

            products[realIndex].stock -= qty;

            for (int i = 0; i < qty; i++) {

                addToInventory(products[realIndex].name);
            }

            saveProducts(products, count);

            updateMoney(money);

            logPurchase(products[realIndex].name,
                        qty,
                        total);

            printf("\nPurchase successful!\n");
        }

        else {

            printf("\nPurchase cancelled.\n");
        }

        printf("\nDo you want to buy another product? (Y/N): ");
        scanf(" %c", &again);

    } while (again == 'Y' || again == 'y');
}

/* MONEY */
float getMoney() {

    FILE *file = fopen("inventory.txt", "r");

    char item[MAX_NAME];
    float money = 500;

    if (file) {

        fscanf(file, "%s %f", item, &money);

        fclose(file);
    }

    return money;
}

void updateMoney(float money) {

    FILE *file = fopen("inventory.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    char item[MAX_NAME];
    int qty;

    fscanf(file, "%s %*f", item);

    fprintf(temp, "Money %.2f\n", money);

    while (fscanf(file, "%s %d", item, &qty) != EOF) {

        fprintf(temp, "%s %d\n", item, qty);
    }

    fclose(file);
    fclose(temp);

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");
}

/* ADD TO INVENTORY */
void addToInventory(char name[]) {

    FILE *file = fopen("inventory.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    char item[MAX_NAME];
    float money;

    int qty;
    int found = 0;

    fscanf(file, "%s %f", item, &money);

    fprintf(temp, "Money %.2f\n", money);

    while (fscanf(file, "%s %d", item, &qty) != EOF) {

        if (strcmp(item, name) == 0) {

            qty++;
            found = 1;
        }

        fprintf(temp, "%s %d\n", item, qty);
    }

    if (!found) {

        fprintf(temp, "%s 1\n", name);
    }

    fclose(file);
    fclose(temp);

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");
}

/* VIEW INVENTORY */
void viewInventory() {

    FILE *file = fopen("inventory.txt", "r");

    char item[MAX_NAME];
    float money;

    int qty;
    int has = 0;

    fscanf(file, "%s %f", item, &money);

    printf("\n=================================================\n");
    printf("                  INVENTORY\n");
    printf("=================================================\n");

    printf("Money : PHP %.2f\n", money);

    printf("-------------------------------------------------\n");

    while (fscanf(file, "%s %d", item, &qty) != EOF) {

        printf("%-20s x%d\n", item, qty);

        has = 1;
    }

    if (!has) {

        printf("No items yet.\n");
    }

    printf("=================================================\n");

    fclose(file);
}

/* PURCHASE HISTORY */
void logPurchase(char name[], int qty, float total) {

    FILE *file = fopen("history.txt", "a");

    fprintf(file,
            "Bought %d %s for PHP %.2f\n",
            qty,
            name,
            total);

    fclose(file);
}

/* VIEW HISTORY */
void viewHistory() {

    FILE *file = fopen("history.txt", "r");

    char line[200];

    if (!file) {

        printf("No history yet.\n");
        return;
    }

    printf("\n=================================================\n");
    printf("                 PURCHASE HISTORY\n");
    printf("=================================================\n");

    while (fgets(line, sizeof(line), file)) {

        printf("%s", line);
    }

    printf("=================================================\n");

    fclose(file);
}
