#include <stdio.h>
#include <stdlib.h>
#include "include/customer.h"
#include "include/admin.h"

int main(){
    int ch = 0;
    printf("\n=== MAIN PAGE ===\n");
    do{
        printf("Login \n[1] Customer \n[2] Admin \n[0] Exit \n");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
            customerScreen();
            break;
            case 2:
            adminScreen();
            break;
        }
    }while(ch != 0);
    if(stocksArray != NULL){
        free(stocksArray);
    }
    return 0;
}
