#ifndef STORE_H
#define STORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/* Batch &Product data struct*/
typedef struct Batch {
 int bid, bproductQty,bproductUnitCost;
 struct Batch *bnext;
} Batch;

typedef struct Product {
 char pid[16];
 char pname[35];
 int pprice;
 Batch *pheadBatch, *ptailBatch;
 struct Product *pnext;
} Product;

///////////////////////////////////////////////////////////////////////

/*Batch  & Product  operate*/
void addBatch(Product *targetProduct, int bid, int bproductQty, int bproductUnitCost) ;
void removeFirstBatch(Product *targetProduct) ;
void freeProducts(Product *plistHead) ;

Product *findProduct(Product *plistHead, char pid[16] );
Product *addProduct(Product *plistHead, char pid[16], char pname[35], int pprice);
Product *importStock (Product *plistHead,char filename[135],int *nextBid);

///////////////////////////////////////////////////////////////////////

/* Query & Report */
void queryProduct(Product *plistHead, char pid[16]);
void report(Product *plistHead,int totalRevenue, int totalCogs, int totalGiftCost);

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/* Cartitem & Cart & Promo data struct*/
typedef struct {   //CartItem
    char cpid[16];
    int cproductQty;
}CartItem;

typedef struct{   //Cart
    char cid[16];
    int cOpenClose;
    CartItem cartItems[100];
    int cproductCount;
}Cart;

///////////////////////////////////////////////////////////////////////

/* Cart operate & gift select*/
Cart *findCart(Cart carts[10], char cid[16]);
Product *findBestGift(Product *plistHead);

void addToCart(Product *plistHead, Cart carts[10], char cid[16], char cpid[16], int cproductQty);

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/* Promo data struct*/
typedef struct{   //Promo
    int promoActive;
    char promoTriggerpid[16];
    int promoMinQty;
    char promoTargetpid[16];
    int promoPercent;
}Promo;

///////////////////////////////////////////////////////////////////////

/*Checkout & file operate*/
void checkout(Product *plistHead, Cart carts[10], char cid[16], int *totalRevenue, int *totalCogs,Promo promo, int *totalGiftCost);
void saveFile(Product *plistHead,char filename[135],int nextBid,Promo promo,int totalRevenue,int totalCogs,int totalGiftCost);

Product *loadFile(Product *plistHead, char filename[135], Cart carts[10], int *nextBid, Promo *promo, int *totalRevenue, int *totalCogs, int *totalGiftCost);

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

#endif // STORE_H
