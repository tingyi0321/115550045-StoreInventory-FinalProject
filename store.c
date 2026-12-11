#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//PRODUCT & BATCH

/* Append a Batch at the end of the Product's queue. */
void addBatch(Product *targetProduct, int bid, int bproductQty, int bproductUnitCost) {
     Batch *newBatch = malloc(sizeof *newBatch);
     if (newBatch == NULL) exit(1);
     newBatch->bid = bid;
     newBatch->bproductQty = bproductQty;
     newBatch->bproductUnitCost = bproductUnitCost;
     newBatch->bnext = NULL;
     if (targetProduct->ptailBatch == NULL) targetProduct->pheadBatch = newBatch; /* queue was empty */
     else targetProduct->ptailBatch->bnext = newBatch;
     targetProduct->ptailBatch = newBatch;
}

///////////////////////////////////////////////////////////////

/* Remove and free the first Batch. */
void removeFirstBatch(Product *targetProduct) {
     Batch *firstBatch = targetProduct->pheadBatch;
     if (firstBatch == NULL) return;
     targetProduct->pheadBatch = firstBatch->bnext;
     if (targetProduct->pheadBatch == NULL) targetProduct->ptailBatch = NULL; /* it was the only Batch */
     free(firstBatch);
}

///////////////////////////////////////////////////////////////

/* Free every Batch of every Product, then the Products. */
void freeProducts(Product *plistHead) {
     Product *currentProduct = plistHead;
     while (currentProduct != NULL) {
     Product *nextProduct = currentProduct->pnext;
     while (currentProduct->pheadBatch != NULL) removeFirstBatch(currentProduct);
     free(currentProduct);
     currentProduct = nextProduct;
     }
}

///////////////////////////////////////////////////////////////

/* Find Product by ID, NULL if not found.*/
 Product *findProduct(Product *plistHead,  char pid[16] ){
    Product *currentProduct = plistHead;
    while (  currentProduct != NULL){
        if (strcmp(currentProduct-> pid , pid) == 0){
            return currentProduct;
        }
        currentProduct = currentProduct->pnext;
    }
    return NULL;
}

///////////////////////////////////////////////////////////////

/* Add new product into the list by ID order. */
Product *addProduct(Product *plistHead, char pid[16], char pname[35], int pprice) {
    Product *newProduct = malloc(sizeof *newProduct);
    if (newProduct == NULL) exit(1);
    newProduct->pheadBatch = NULL;
    newProduct->ptailBatch = NULL;
    strcpy(newProduct->pid, pid);
    strcpy(newProduct->pname, pname);
    newProduct->pprice = pprice;
    newProduct->pnext = NULL;
    if (plistHead == NULL || strcmp(pid, plistHead->pid) < 0) {
        newProduct->pnext = plistHead;
        return newProduct;
    }
    Product *currentProduct = plistHead;
    while (currentProduct->pnext != NULL && strcmp(currentProduct->pnext->pid, pid) < 0) {
         currentProduct= currentProduct->pnext;
    }
    newProduct->pnext = currentProduct->pnext;
    currentProduct->pnext = newProduct;
    return plistHead;
}

///////////////////////////////////////////////////////////////

/*Import stock batch from file. */
Product *importStock(Product *plistHead,char filename[135],int *nextBid){
    FILE * stockfile = NULL;
    stockfile = fopen(filename, "r");
    if (stockfile == NULL){
        printf("ERR FILE_OPEN\n");
        return plistHead;
    }
    int importBatchCount = 0;
    char pid[16];
    char pname[35];
    int bproductQty, bproductUnitCost;
    char line[135];
    while (fgets(line, sizeof(line), stockfile) != NULL){
        char *posHashtag = strstr(line, "###");
        int pidLen = posHashtag - line;
        for(int pidLenIdx = 0; pidLenIdx< pidLen; pidLenIdx++){
            pid[pidLenIdx] = line[pidLenIdx];
        }
        pid[pidLen] = '\0';
        char *posAt = strstr(line,"@@@");
        int pnameLen  = posAt - (posHashtag + 3);
        for(int pnameLenIdx = 0; pnameLenIdx< pnameLen; pnameLenIdx++){
            pname[pnameLenIdx] = line[(pidLen + 3) + pnameLenIdx];
        }
        pname[pnameLen] = '\0';
        bproductQty = atoi(posAt+3);
        char *posAnd = strstr(line, "&&&");
        bproductUnitCost = atoi(posAnd+3);

        Product* targetProduct = findProduct(plistHead, pid);
        if (targetProduct == NULL){
            plistHead = addProduct(plistHead, pid,pname, -1);
            targetProduct = findProduct(plistHead, pid);
        }
        addBatch(targetProduct, *nextBid, bproductQty, bproductUnitCost);
        importBatchCount++;
        (*nextBid)++;
    }
    fclose(stockfile);
    printf("OK IMPORT %d\n", importBatchCount);
    return plistHead;
}

///////////////////////////////////////////////////////////////

/*Query Product*/
void queryProduct(Product *plistHead, char pid[16]) {
Product *targetProduct = findProduct(plistHead,pid);
if(targetProduct == NULL){
    printf("ERR NO_PRODUCT\n");
}
else{
     Batch *currentBatch;
     int ptotalStock = 0;
     for (currentBatch = targetProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch->bnext){
        ptotalStock+= (currentBatch->bproductQty);
     }
     if (targetProduct->pprice == -1){
        printf("QUERY %s %s price=none stock=%d\n", targetProduct->pid,targetProduct->pname,ptotalStock);
     }
     else{
        printf("QUERY %s %s price=%d stock=%d\n", targetProduct->pid,targetProduct->pname,targetProduct->pprice,ptotalStock);
     }
     for (currentBatch = targetProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch->bnext)
     printf("  #%d qty=%d cost=%d\n", currentBatch->bid, currentBatch->bproductQty, currentBatch->bproductUnitCost);
}
}

///////////////////////////////////////////////////////////////

/*Report current inventory values*/
void report(Product *plistHead,int totalRevenue, int totalCogs, int totalGiftCost) {
    printf("REPORT\n");
    Batch *currentBatch;
    Product *currentProduct = plistHead;
    while (currentProduct != NULL){
    int ptotalStock = 0, ptotalValue = 0;
     for (currentBatch = currentProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch->bnext){
        ptotalStock+= (currentBatch->bproductQty);
        ptotalValue+= (currentBatch->bproductQty)*(currentBatch->bproductUnitCost);
     }
     if (ptotalStock>0){
        printf("  %s stock=%d value=%d\n", currentProduct->pid, ptotalStock, ptotalValue);
     }
     currentProduct = currentProduct->pnext;
    }
    printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n", totalRevenue, totalCogs, totalGiftCost, totalRevenue-totalCogs-totalGiftCost);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//CART&GIFT

/* Find Cart by ID, NULL if not found.*/
Cart *findCart(Cart carts[10], char cid[16]){
    for (int cartIdx = 0; cartIdx < 10; cartIdx++){
        Cart *currentCart = &carts[cartIdx];
        if(currentCart->cOpenClose == 1 && strcmp(currentCart->cid, cid)==0){
            return currentCart;
        }
    }
    return NULL;
}

///////////////////////////////////////////////////////////////

/* Add Product to Cart */
void addToCart(Product *plistHead, Cart carts[10], char cid[16], char cpid[16], int cproductQty){
    Cart *targetCart = findCart(carts,cid);
    if (targetCart == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    if(findProduct(plistHead, cpid) == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    for ( int cartItemIdx = 0; cartItemIdx < targetCart->cproductCount ; cartItemIdx++){
        CartItem *currentCartItem = &targetCart->cartItems[cartItemIdx];
        if (strcmp(cpid, currentCartItem->cpid) == 0){
            currentCartItem->cproductQty += cproductQty;
            printf("OK ADD %s %s %d\n", cid, cpid,currentCartItem->cproductQty);
            return;
        }

    }
        CartItem *newCartItem = &targetCart->cartItems[targetCart->cproductCount];
        strcpy(newCartItem->cpid, cpid);
        newCartItem->cproductQty = cproductQty;
        targetCart->cproductCount++;
        printf("OK ADD %s %s %d\n", cid, cpid, cproductQty);
}

///////////////////////////////////////////////////////////////

/*Find best gift */
Product *findBestGift(Product *plistHead){
    Product *bestGiftProduct = NULL;
    Product* currentGiftProduct = plistHead;
    int minGiftPriceDiff = 0;
    while (currentGiftProduct != NULL){
        Batch *currentGiftFirstBatch = currentGiftProduct->pheadBatch;
        if(currentGiftProduct->pprice != -1 && currentGiftFirstBatch != NULL){
            int giftPriceDiff = currentGiftProduct->pprice - currentGiftFirstBatch->bproductUnitCost;
            if(bestGiftProduct == NULL || giftPriceDiff < minGiftPriceDiff){
                minGiftPriceDiff = giftPriceDiff;
                bestGiftProduct = currentGiftProduct;
            }
        }
        currentGiftProduct= currentGiftProduct->pnext;
    }
    return bestGiftProduct;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//CHECKOUT&FILE

/* Checkout */
void checkout(Product *plistHead, Cart carts[10], char cid[16], int *totalRevenue, int *totalCogs, Promo promo, int *totalGiftCost){
    Cart *targetCart = findCart(carts,cid);
    if (targetCart == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    // Cart items sorted by Product ID
    for (int csortRound = 0; csortRound < targetCart->cproductCount - 1; csortRound++) {
        for (int cartItemIdx = 0; cartItemIdx < targetCart->cproductCount - 1 - csortRound; cartItemIdx++) {
            CartItem *currentCartItem = &targetCart->cartItems[cartItemIdx];
            CartItem *nextCartItem = &targetCart->cartItems[cartItemIdx + 1];
            if (strcmp(currentCartItem->cpid, nextCartItem->cpid) > 0) {
                CartItem swapCartItem = *currentCartItem;
                *currentCartItem = *nextCartItem;
                *nextCartItem = swapCartItem;
            }
        }
    }
    // Promo or not?
    int promoTriggered = 0;
    if(promo.promoActive == 1){
        for (int cartItemIdx = 0; cartItemIdx < targetCart->cproductCount; cartItemIdx++) {
                CartItem *currentCartItem = &targetCart->cartItems[cartItemIdx];
                if(strcmp(currentCartItem->cpid, promo.promoTriggerpid) == 0 &&currentCartItem->cproductQty >= promo.promoMinQty){
                    promoTriggered=1;
                }
            }
    }

    // Check Product have price ? Enough stock?
    for (int cartItemIdx = 0; cartItemIdx < targetCart->cproductCount;cartItemIdx++){
        CartItem *currentCartItem = &targetCart->cartItems[cartItemIdx];
        Product *targetCartProduct = findProduct(plistHead, currentCartItem->cpid);

        if (targetCartProduct->pprice == -1){
            printf("ERR NO_PRICE\n");
            targetCart->cOpenClose = 0;
            return;
        }

        int ptotalStock = 0;
        for (Batch * currentBatch = targetCartProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch -> bnext){
            ptotalStock += currentBatch->bproductQty;
        }

        if (ptotalStock < currentCartItem->cproductQty){
            printf("ERR INSUFFICIENT %s\n", targetCartProduct->pid);
            targetCart->cOpenClose = 0;
            return;
        }
    }

    // Print receipt & calculate money & deduct stock from oldest batch.
    printf("RECEIPT %s\n", cid);
    int receiptTotal = 0, receiptCost = 0;
    for (int cartItemIdx = 0; cartItemIdx < targetCart->cproductCount; cartItemIdx++) {
        CartItem *currentCartItem = &targetCart->cartItems[cartItemIdx];
        Product *targetCartProduct = findProduct(plistHead,currentCartItem->cpid);

        if (promoTriggered == 1 && strcmp(currentCartItem->cpid, promo.promoTargetpid) == 0) {
            int cartItemSubtotal = (targetCartProduct->pprice * currentCartItem->cproductQty * promo.promoPercent + 50) / 100;
            receiptTotal += cartItemSubtotal;
            printf("  %s x%d @%d *%d%% = %d\n", currentCartItem->cpid, currentCartItem->cproductQty, targetCartProduct->pprice, promo.promoPercent, cartItemSubtotal);
        }
        else {
            int cartItemSubtotal = currentCartItem->cproductQty * targetCartProduct->pprice;
            receiptTotal += cartItemSubtotal;
            printf("  %s x%d @%d = %d\n", currentCartItem->cpid, currentCartItem->cproductQty, targetCartProduct->pprice, cartItemSubtotal);
        }

        int cproductNeed = currentCartItem->cproductQty;
        while (cproductNeed > 0 && targetCartProduct->pheadBatch != NULL){
            Batch *firstBatch = targetCartProduct->pheadBatch;
            if (firstBatch->bproductQty > cproductNeed){
                receiptCost += cproductNeed * firstBatch->bproductUnitCost;
                firstBatch->bproductQty -= cproductNeed;
                cproductNeed = 0;
            }
            else{
                receiptCost += firstBatch->bproductQty * firstBatch->bproductUnitCost;
                cproductNeed -=firstBatch->bproductQty;
                removeFirstBatch(targetCartProduct);
            }
        }
    }

    // Total revenue & Total cogs& Close cart
    *totalRevenue +=receiptTotal;
    *totalCogs +=receiptCost;
    targetCart->cOpenClose = 0;

    printf("TOTAL %d\nCOST %d\n", receiptTotal,receiptCost);

    // Calculate gift amount
    int earnedGifts = receiptTotal / 1000;
    int actualGivenGifts = 0;
    int receiptGiftCost = 0;

    for (int giftIdx = 0; giftIdx <earnedGifts; giftIdx++){
        Product *giftProduct = findBestGift(plistHead);
        if (giftProduct == NULL){
            break;
        }
        Batch* giftProductFirstBatch = giftProduct->pheadBatch;
        int giftUnitCost = giftProductFirstBatch->bproductUnitCost;
        printf("GIFT %s @%d\n", giftProduct->pid, giftUnitCost);
        giftProductFirstBatch->bproductQty--;
        if (giftProductFirstBatch->bproductQty == 0){
            removeFirstBatch(giftProduct);
        }
        receiptGiftCost += giftUnitCost;
        actualGivenGifts++;
    }

    if (actualGivenGifts ==0){
        printf("GIFT none\n");
    }
    if (actualGivenGifts < earnedGifts){
        printf("GIFT_SHORT %d\n", earnedGifts-actualGivenGifts);
    }
    *totalGiftCost += receiptGiftCost;

    printf("PROFIT %d\n", receiptTotal - receiptCost - receiptGiftCost);
}

///////////////////////////////////////////////////////////////

/*Save file*/
void saveFile(Product *plistHead,char filename[135],int nextBid,Promo promo,int totalRevenue,int totalCogs,int totalGiftCost){
    FILE *savefile = NULL;
    savefile = fopen(filename,"w");
    if (savefile == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    int totalProductCount = 0, totalBatchCount = 0;
    Product *currentProduct = plistHead;
    while (currentProduct != NULL) {
        totalProductCount++;
        for (Batch *currentBatch = currentProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch->bnext) {
            totalBatchCount++;
        }
        currentProduct = currentProduct->pnext;
    }
    fprintf(savefile, "NEXT_BATCH %d\n", nextBid);
    fprintf(savefile, "PRODUCTS %d\n", totalProductCount);
    currentProduct = plistHead;
    while (currentProduct != NULL) {
        fprintf(savefile, "%s %d\n", currentProduct->pid, currentProduct->pprice);
        fprintf(savefile, "%s\n", currentProduct->pname);
        currentProduct = currentProduct->pnext;
    }
    fprintf(savefile, "PROMO %d\n", promo.promoActive);
    if (promo.promoActive == 1){
        fprintf(savefile,"%s %d %s %d\n", promo.promoTriggerpid ,promo.promoMinQty ,promo.promoTargetpid ,promo.promoPercent);
    }
    fprintf(savefile,"TOTALS %d %d %d\n", totalRevenue, totalCogs, totalGiftCost);
    fprintf(savefile, "BATCHES %d\n", totalBatchCount);
    currentProduct = plistHead;
    while (currentProduct != NULL) {
        for (Batch *currentBatch = currentProduct->pheadBatch; currentBatch != NULL; currentBatch = currentBatch->bnext){
            fprintf(savefile, "%s %d %d %d\n", currentProduct->pid, currentBatch->bid, currentBatch->bproductQty, currentBatch->bproductUnitCost);
        }
            currentProduct = currentProduct->pnext;
    }
    fclose(savefile);
    printf("OK SAVE\n");
}

///////////////////////////////////////////////////////////////

/*Load file*/
Product *loadFile(Product *plistHead, char filename[135], Cart carts[10], int *nextBid, Promo *promo, int *totalRevenue, int *totalCogs, int *totalGiftCost){
    FILE *loadfile = NULL;
    loadfile = fopen(filename,"r");
    if (loadfile == NULL){
        printf("ERR FILE_OPEN\n");
        return plistHead;
    }
    freeProducts(plistHead);
    Product *newplistHead = NULL;
    for (int cartIdx = 0; cartIdx < 10; cartIdx++){
        carts[cartIdx].cOpenClose = 0;
    }
    promo->promoActive = 0;

    char sectionName[35],pid[16];
    int pprice,bid,bproductQty,bproductUnitCost;
    fscanf(loadfile, "%s%d", sectionName, nextBid);
    int totalProductCount;
    fscanf(loadfile, "%s %d", sectionName, &totalProductCount);
    for (int productIdx = 0; productIdx < totalProductCount; productIdx++){
        fscanf(loadfile, "%s %d", pid, &pprice);
        char skipNewline[16] , pname[35];
        fgets(skipNewline, sizeof(skipNewline), loadfile);
        fgets(pname, sizeof(pname), loadfile);
        for (int pnameLenIdx = 0; pnameLenIdx < (int)strlen(pname); pnameLenIdx++) {
            if (pname[pnameLenIdx] == '\n') {
                pname[pnameLenIdx] = '\0';
            }
        }
        newplistHead = addProduct(newplistHead, pid, pname, pprice);
        }

    fscanf(loadfile, "%s%d", sectionName, &promo->promoActive);
    if(promo->promoActive == 1){
        fscanf(loadfile, "%s%d%s%d", promo->promoTriggerpid, &promo->promoMinQty, promo->promoTargetpid, &promo->promoPercent);
    }

    fscanf(loadfile, "%s%d%d%d", sectionName, totalRevenue, totalCogs, totalGiftCost);

    int totalBatchCount = 0;
    fscanf(loadfile, "%s %d", sectionName, &totalBatchCount);
    for(int batchIdx = 0; batchIdx < totalBatchCount; batchIdx++){
        fscanf(loadfile, "%s%d%d%d", pid, &bid, &bproductQty, &bproductUnitCost);
        Product *targetProduct = findProduct(newplistHead, pid);
        addBatch(targetProduct,bid,bproductQty,bproductUnitCost);
    }

    fclose(loadfile);
    printf("OK LOAD\n");
    return newplistHead;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
