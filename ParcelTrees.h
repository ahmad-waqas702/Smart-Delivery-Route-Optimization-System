#ifndef PARCELTREES_H
#define PARCELTREES_H

#include "CustomerParcel.h"

struct BSTNode
{
    int key;
    Parcel* parcel;
    BSTNode* left;
    BSTNode* right;
};

struct AVLNode
{
    int key;
    Parcel* parcel;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class ParcelTrees
{
private:
    BSTNode* bstRoot;
    AVLNode* avlRoot;

    BSTNode* bstInsert(BSTNode* node, Parcel* parcel);
    BSTNode* bstSearch(BSTNode* node, int key, int& steps);
    void bstInorder(BSTNode* node);
    void bstPreorder(BSTNode* node);
    int bstHeight(BSTNode* node);
    int bstCount(BSTNode* node);
    void deleteBST(BSTNode* node);

    int getHeight(AVLNode* node);
    void updateHeight(AVLNode* node);
    int balanceFactor(AVLNode* node);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* avlInsert(AVLNode* node, Parcel* parcel);
    AVLNode* avlSearch(AVLNode* node, int key, int& steps);
    void avlInorder(AVLNode* node);
    void deleteAVL(AVLNode* node);

public:
    ParcelTrees();
    ~ParcelTrees();
    void insert(Parcel* parcel);
    void displayBST();
    void displayAVL();
    void compareTrees();
};

#endif