#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int main()
{
    ////////////////////////////////////////////////
    Product *plistHead = NULL;
    Product * targetProduct = NULL;
    char command[130];
    int nextBid = 1;
    char pid[16];
    int pprice;
    int totalRevenue=0, totalCogs=0, totalGiftCost=0;
    ////////////////////////////////////////////////
    Cart carts[10];
    char cid[16];
    int cproductQty;
    for (int cartIdx=0; cartIdx< 10; cartIdx++){
        carts[cartIdx].cOpenClose = 0;
    }
    ////////////////////////////////////////////////
    Promo promo;
    promo.promoActive =0;
    ////////////////////////////////////////////////
    while (scanf("%s", command) == 1){
    if ( strcmp(command, "IMPORT") == 0){
        char filename[135];
        scanf("%134s", filename);
        plistHead = importStock(plistHead, filename,&nextBid);
    }
    else if (strcmp(command, "PRICE") == 0){
        scanf("%s%d", pid, &pprice);
        targetProduct = findProduct(plistHead,pid);
        if (targetProduct== NULL){
            printf("ERR NO_PRODUCT\n");
        }
        else{
            targetProduct->pprice = pprice;
            printf("OK PRICE %s %d\n", pid,pprice);
        }
    }
    else if (strcmp(command, "PROMO") == 0){
            scanf("%s%d%s%d", promo.promoTriggerpid, &promo.promoMinQty, promo.promoTargetpid, &promo.promoPercent);
            promo.promoActive = 1;
            printf("OK PROMO\n");
    }
    else if (strcmp(command, "CART") == 0){
            scanf("%s", cid);
            for (int cartIdx=0; cartIdx< 10; cartIdx++){
                Cart *currentCart = &carts[cartIdx];
                if(currentCart->cOpenClose == 0){
                    currentCart->cOpenClose = 1;
                    strcpy( currentCart->cid , cid);
                    currentCart->cproductCount = 0;
                    printf("OK CART %s\n", cid);
                    break;
                }
            }
    }
    else if (strcmp(command, "ADD") == 0){
        scanf("%s%s%d", cid, pid, &cproductQty);
        addToCart(plistHead, carts, cid, pid, cproductQty);
    }
    else if (strcmp(command, "CHECKOUT") == 0){
        scanf("%s",cid);
        checkout(plistHead,carts, cid, &totalRevenue, &totalCogs,promo,&totalGiftCost);
    }
    else if (strcmp(command, "QUERY") == 0){
        scanf("%s", pid);
        queryProduct(plistHead, pid);
    }
    else if (strcmp(command, "REPORT") == 0){
        report(plistHead,totalRevenue, totalCogs, totalGiftCost);
    }
    else if (strcmp(command, "SAVE") == 0){
        char filename[135];
        scanf("%134s", filename);
        saveFile(plistHead,filename,nextBid,promo, totalRevenue, totalCogs, totalGiftCost);
    }
    else if (strcmp(command, "LOAD") == 0){
        char filename[135];
        scanf("%134s", filename);
        plistHead = loadFile(plistHead, filename, carts, &nextBid, &promo, &totalRevenue, &totalCogs, &totalGiftCost);
    }
    else if (strcmp(command, "QUIT") == 0){
        freeProducts(plistHead);
        printf("BYE\n");
        break;
    }
    }
    ////////////////////////////////////////////////
    return 0;
}
