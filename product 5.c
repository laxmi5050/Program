#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 5
#define FILENAME "products.txt"

/* Structure */
struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    float total_price;
};

/* Function prototypes */
void input_products();
void save_products_to_file(struct Product p[], int count);
void display_products();
void search_product();

/* Main function */
int main() {
    clrscr();

    input_products();      /* store hard-coded data */
    display_products();    /* display all products + total bill */
    search_product();      /* search by product ID */

    getch();
    return 0;
}

/* Hard-coded product input */
void input_products() {
    struct Product products[MAX_PRODUCTS] = {
        {101, "Pen", 10, 5.0, 0},
        {102, "Pencil", 20, 3.0, 0},
        {103, "Book", 5, 50.0, 0},
        {104, "Eraser", 15, 2.0, 0},
        {105, "Scale", 8, 10.0, 0}
    };

    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        products[i].total_price =
            products[i].quantity * products[i].price;
    }

    save_products_to_file(products, MAX_PRODUCTS);
}

/* Save data to file */
void save_products_to_file(struct Product p[], int count) {
    FILE *fp;
    int i;

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("File error\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %d %.2f %.2f\n",
                p[i].id, p[i].name,
                p[i].quantity, p[i].price,
                p[i].total_price);
    }
    fclose(fp);
}

/* Display all products and total bill */
void display_products() {
    FILE *fp;
    struct Product p;
    float bill = 0;

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No data found\n");
        return;
    }

    printf("\nProduct Details\n");
    printf("---------------------------------------------\n");
    printf("ID   Name     Qty   Price   Total\n");
    printf("---------------------------------------------\n");

    while (fscanf(fp, "%d %s %d %f %f",
           &p.id, p.name,
           &p.quantity, &p.price,
           &p.total_price) != EOF) {

        printf("%-4d %-8s %-5d %-7.2f %-7.2f\n",
               p.id, p.name,
               p.quantity, p.price,
               p.total_price);

        bill += p.total_price;
    }

    printf("---------------------------------------------\n");
    printf("Total Bill = %.2f\n", bill);

    fclose(fp);
}

/* Search product by Product ID */
void search_product() {
    FILE *fp;
    struct Product p;
    int sid, found = 0;

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("File not found\n");
        return;
    }

    printf("\nEnter Product ID to search: ");
    scanf("%d", &sid);

    while (fscanf(fp, "%d %s %d %f %f",
           &p.id, p.name,
           &p.quantity, &p.price,
           &p.total_price) != EOF) {

        if (p.id == sid) {
            printf("\nProduct Found\n");
            printf("ID       : %d\n", p.id);
            printf("Name     : %s\n", p.name);
            printf("Quantity : %d\n", p.quantity);
            printf("Price    : %.2f\n", p.price);
            printf("Total    : %.2f\n", p.total_price);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found\n");

    fclose(fp);
}