#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../include/admin.h"
#define MAX_STOCK 50

void addItems(htable_t *items);
void initTable(htable_t *hashTable);
minHeap_t *initHeap(int n);
void constructHeap(minHeap_t *heap, int n);
void displayStocks(int topEle);
void debugAddItems(); //add 5 hardcoded items
void lookUpItem();
int hashFn(int itemID);

htable_t items[MAX_STOCK];//Hash table of 50 unique items
minHeap_t *stocksArray = NULL;
int noOfItems = 0;
bool isInit = false;

void adminScreen(){
    stocksArray = initHeap(MAX_STOCK);
    if(!isInit){ //initialize table only once
        initTable(items);
        isInit = true;
    }
    int ch = 0;
    do{
        printf("\n\t\t===== ADMIN PAGE =====\t\t\n");
        printf("Enter \n[1] Add Items \n[2] View Least Stock \n[3] View all Items \n[4] Search Item\n[0] Logout\n");
        scanf("%d", &ch);
        switch (ch) {
            case -1:
                debugAddItems();
            break;
            case 1:
                addItems(items);
            break;
            case 2:
            {
                // basically Print the top 3 items with the least stock
                int j = 0;
                for (int i = 0; i < MAX_STOCK; i++) {
                    if(items[i].used == 1){
                        stocksArray[j++].ptr = &items[i].product;
                    }
                }
                constructHeap(stocksArray , j);
                noOfItems = j;
                int min = (j < 3) ? j : 3;
                if(min > 0){
                    displayStocks(min);
                }
                else{
                    printf("No stocks to display :(\n");
                }
            }
            break;
            case 3:
            // basically Print all the elements.
            for (int i = 0; i < MAX_STOCK; i++) {
                if(items[i].used == 1){
                    printf("\nname : %s\nstock : %d\nid : %d\n",
                        items[i].product.name,
                        items[i].product.stock,
                        items[i].product.id);
                }
            }
            break;
            case 4:
                lookUpItem();
            break;
        }
    }while(ch != 0);
}

void lookUpItem(){
    int ch = 0;
    printf("\n\n[1]search by ID (faster)\n[2]search by name (slower)\n");
    scanf("%d",&ch);
    if(ch == 1){
        //search by ID
        int idToSearch = 0;
        printf("Enter the ID : ");
        scanf("%d", &idToSearch);
        int hash = hashFn(idToSearch);
        int start = hash;
        while (items[hash].used == 1) {
            if(items[hash].product.id == idToSearch){
                printf("Item : %d\n%d nos.\n%s\n%s\n₹%.2f\n\n",
                                items[hash].product.id,
                                items[hash].product.stock,
                                items[hash].product.name,
                                items[hash].product.category,
                                items[hash].product.price
                            );
                return;
            }
            hash = (hash + 1) % MAX_STOCK;
            if(start == hash){
                return;
            }
        }
        printf("Item not found!");
        return;
    }
    else if(ch == 2){
        //search by name
    }
    return;
}

void displayStocks(int max){
    printf("\n=== ITEMS TO STOCK ===\n");
    for (int i = 0; i < max; i++) {
        printf("\nname : %s\nstock : %d\nid : %d\n",
            stocksArray[i].ptr -> name,
            stocksArray[i].ptr -> stock,
            stocksArray[i].ptr -> id);
    }
}

minHeap_t *initHeap(int n){
    minHeap_t *heap = (minHeap_t*)malloc(sizeof(minHeap_t) * n);
    if(heap == NULL){
        printf("Memory allocation error");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        heap[i].ptr = NULL;
    }
    return heap;
}

void constructHeap(minHeap_t heap[], int n){
    for (int i = n/2 -1; i >= 0; i--) {
        int k = i;
        minHeap_t v = heap[k];
        bool heapBool = false;
        while(!heapBool && 2*k + 1 < n){
            int j = 2*k + 1;
            if (j + 1 < n && heap[j].ptr->stock >= heap[j + 1].ptr->stock){
                                j++;
                            }
            if(v.ptr -> stock <= heap[j].ptr -> stock){
                heapBool = true;
            }
            else{
                heap[k] = heap[j];
                k = j;
            }
        }
        heap[k] = v;
    }
}

int hashFn(int itemID){
    return itemID % MAX_STOCK;
}

void initTable(htable_t *hashTable){
    for (int i = 0; i < MAX_STOCK; i++) {
        hashTable[i].used = 0;
    }
}

item_t *getItem(){
    item_t *newItem = (item_t*)malloc(sizeof(item_t));
    if(newItem == NULL){
        printf("Memory allocation failed!");
        exit(1);
    }
    printf("\n=== Item ===\n");
    printf("ID : ");
    scanf("%d", &(newItem -> id));
    printf("Name : ");
    scanf("%49s", newItem -> name);
    printf("Stock : ");
    scanf("%d",&(newItem -> stock));
    printf("Price : ₹");
    scanf("%f", &(newItem -> price));
    printf("Category : ");
    scanf("%29s", newItem -> category);
    return newItem;
}

void addItems(htable_t *items){
    printf("Enter the Item details : ");
    item_t *item = getItem();
    int hash = hashFn(item -> id);
    if(items[hash].used == 0){  //no such items is there
        items[hash].used = 1;
        items[hash].product = *item;
    }
    else{
        while(items[hash].used == 1){
            hash = (hash+1)%MAX_STOCK;
        }
        items[hash].used = 1;
        items[hash].product = *item;
    }
    printf("\n\nADDED ITEM %s\n\n", item->name);
}

void debugAddItems() {
    item_t sampleItems[5]={
        {101, "Oreo", 25, 50.00, "Snacks"},
        {102, "Coke", 40, 35.00, "Beverages"},
        {103, "Rice", 100, 60.00, "Grains"},
        {104, "Shampoo", 30, 85.50, "Toiletries"},
        {105, "Bread", 15, 25.00, "Bakery"}};

    for(int i = 0; i < 5; i++){
        int hash = hashFn(sampleItems[i].id);
        while(items[hash].used == 1){
            hash = (hash + 1) % MAX_STOCK;
        }
        items[hash].used = 1;
        items[hash].product = sampleItems[i];
    }
}
