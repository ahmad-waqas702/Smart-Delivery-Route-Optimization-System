#ifndef DISPATCHMANAGER_H
#define DISPATCHMANAGER_H

#include "CustomerParcel.h"
enum ParcelStatus
{
    PENDING,
    PROCESSED,
    DELIVERED
};
struct QueueNode
{
    Parcel* parcel;
    QueueNode* next;
};

class ParcelQueue
{
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    ParcelQueue();
    ~ParcelQueue();
    void enqueue(Parcel* parcel);
    void enqueueFront(Parcel* parcel);
    Parcel* dequeue();
    Parcel* peek();
    bool isEmpty();
    int size();
    void display();
};

struct HeapEntry
{
    Parcel* parcel;
    int priority;
    int arrivalOrder;
};

class MaxHeap
{
private:
    HeapEntry* entries;
    int count;
    int capacity;

    bool comesFirst(HeapEntry a, HeapEntry b);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void grow();

public:
    MaxHeap();
    MaxHeap(const MaxHeap& other);
    ~MaxHeap();
    MaxHeap& operator=(const MaxHeap& other);
    void insert(Parcel* parcel);
    Parcel* extractTop();
    Parcel* peek();
    bool isEmpty();
    int size();
    void display();
};

class DispatchManager
{
private:
    ParcelQueue normalQueue;
    MaxHeap urgentHeap;
    int arrivalCounter;

public:
    DispatchManager();
    void addNormalRequest(Parcel* parcel);
    void addUrgentRequest(Parcel* parcel);
    Parcel* processNextDelivery(bool& wasUrgent);
    void restoreProcessed(Parcel* parcel, bool wasUrgent);
    void displayPendingDeliveries();
};

#endif