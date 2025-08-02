#include <stdio.h>
#include "../include/admin.h"

void displayAllItems();

void customerScreen(){
    int ch = 0;
    do{
        printf("\n\t\t===== CUSTOMER PAGE =====\t\t\n");
        printf("Enter \n[1] Shop Item \n[2] Shopping Cart \n[3] Purchase History \n[4] Profile \n[0] Logout\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                displayAllItems(); //basically window shop
            break;
            case 2:
                //Cart();
            break;
        }
    }while(ch != 0);
}

void displayAllItems(){
    printf("\n=== Available Items ===\n");
    int j = 1;
    for (int i = 0; i < MAX_STOCK; i++) {
        if(items[i].used == 1 && items[i].product.stock > 0){
            printf("Item : %d\n%d nos.\n%s\n%s\n₹%.2f\n\n",
                j++,
                items[i].product.id,
                items[i].product.name,
                items[i].product.category,
                items[i].product.price
            );
        }
    }
}
