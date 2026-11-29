#include "ParcelTrees.h"
#include <iostream>
using namespace std;

ParcelTrees::ParcelTrees()
{
    bstRoot = 0;
    avlRoot = 0;
}

ParcelTrees::~ParcelTrees()
{
    deleteBST(bstRoot);
    deleteAVL(avlRoot);
}

BSTNode* ParcelTrees::bstInsert(BSTNode* node, Parcel* parcel)
{
    if (node == 0)
    {
        BSTNode* temp = new BSTNode;
        temp->key = parcel->trackingID;
        temp->parcel = parcel;
        temp->left = 0;
        temp->right = 0;
        return temp;
    }

    if (parcel->trackingID < node->key)
        node->left = bstInsert(node->left, parcel);
    else if (parcel->trackingID > node->key)
        node->right = bstInsert(node->right, parcel);

    return node;
}

BSTNode* ParcelTrees::bstSearch(BSTNode* node, int key, int& steps)
{
    while (node != 0)
    {
        steps++;

        if (key == node->key)
            return node;

        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }

    return 0;
}

void ParcelTrees::bstInorder(BSTNode* node)
{
    if (node == 0)
        return;

    bstInorder(node->left);
    cout << node->key << " ";
    bstInorder(node->right);
}

void ParcelTrees::bstPreorder(BSTNode* node)
{
    if (node == 0)
        return;

    cout << node->key << " ";
    bstPreorder(node->left);
    bstPreorder(node->right);
}

int ParcelTrees::bstHeight(BSTNode* node)
{
    if (node == 0)
        return 0;

    int leftHeight = bstHeight(node->left);
    int rightHeight = bstHeight(node->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int ParcelTrees::bstCount(BSTNode* node)
{
    if (node == 0)
        return 0;

    return 1 + bstCount(node->left) + bstCount(node->right);
}

void ParcelTrees::deleteBST(BSTNode* node)
{
    if (node == 0)
        return;

    deleteBST(node->left);
    deleteBST(node->right);
    delete node;
}

int ParcelTrees::getHeight(AVLNode* node)
{
    if (node == 0)
        return 0;

    return node->height;
}

void ParcelTrees::updateHeight(AVLNode* node)
{
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);

    node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int ParcelTrees::balanceFactor(AVLNode* node)
{
    if (node == 0)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

AVLNode* ParcelTrees::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

AVLNode* ParcelTrees::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

AVLNode* ParcelTrees::avlInsert(AVLNode* node, Parcel* parcel)
{
    if (node == 0)
    {
        AVLNode* temp = new AVLNode;
        temp->key = parcel->trackingID;
        temp->parcel = parcel;
        temp->height = 1;
        temp->left = 0;
        temp->right = 0;
        return temp;
    }

    if (parcel->trackingID < node->key)
        node->left = avlInsert(node->left, parcel);
    else if (parcel->trackingID > node->key)
        node->right = avlInsert(node->right, parcel);
    else
        return node;

    updateHeight(node);
    int balance = balanceFactor(node);

    if (balance > 1 && parcel->trackingID < node->left->key)
        return rotateRight(node);

    if (balance < -1 && parcel->trackingID > node->right->key)
        return rotateLeft(node);

    if (balance > 1 && parcel->trackingID > node->left->key)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && parcel->trackingID < node->right->key)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AVLNode* ParcelTrees::avlSearch(AVLNode* node, int key, int& steps)
{
    while (node != 0)
    {
        steps++;

        if (key == node->key)
            return node;

        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }

    return 0;
}

void ParcelTrees::avlInorder(AVLNode* node)
{
    if (node == 0)
        return;

    avlInorder(node->left);
    cout << node->key << " ";
    avlInorder(node->right);
}

void ParcelTrees::deleteAVL(AVLNode* node)
{
    if (node == 0)
        return;

    deleteAVL(node->left);
    deleteAVL(node->right);
    delete node;
}

void ParcelTrees::insert(Parcel* parcel)
{
    bstRoot = bstInsert(bstRoot, parcel);
    avlRoot = avlInsert(avlRoot, parcel);
}

void ParcelTrees::displayBST()
{
    cout << "BST inorder: ";
    bstInorder(bstRoot);
    cout << "\nBST preorder: ";
    bstPreorder(bstRoot);
    cout << "\nBST height: " << bstHeight(bstRoot);
    cout << "\nBST nodes: " << bstCount(bstRoot) << "\n";
}

void ParcelTrees::displayAVL()
{
    cout << "AVL inorder: ";
    avlInorder(avlRoot);
    cout << "\nAVL height: " << getHeight(avlRoot) << "\n";
}

void ParcelTrees::compareTrees()
{
    displayBST();
    displayAVL();

    int key;
    cout << "Enter a tracking ID to compare search steps: ";
    cin >> key;

    int bstSteps = 0;
    int avlSteps = 0;

    BSTNode* b = bstSearch(bstRoot, key, bstSteps);
    AVLNode* a = avlSearch(avlRoot, key, avlSteps);

    cout << "BST search: " << (b != 0 ? "Found" : "Not found");
    cout << ", steps: " << bstSteps << "\n";

    cout << "AVL search: " << (a != 0 ? "Found" : "Not found");
    cout << ", steps: " << avlSteps << "\n";
}