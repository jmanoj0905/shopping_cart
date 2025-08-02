#ifndef ADMIN_H
#define ADMIN_H
#define MAX_STOCK 50
typedef struct{
    int id;
    char name[50];
    int stock;
    float price;
    char category[30];
}item_t;
typedef struct{
    int used;
    item_t product;
}htable_t;
typedef struct{
    item_t *ptr;
}minHeap_t;

extern htable_t items[MAX_STOCK]; //Global access hashtable of items.
extern minHeap_t *stocksArray;
extern int noOfItems;
// void initTable(htable_t *hashTable);
// void addItems(htable_t *items);
void displayStocks(int topEle);
void adminScreen();
// minHeap_t *initHeap(int n);
// void constructHeap(minHeap_t *heap, int n);
#endif
