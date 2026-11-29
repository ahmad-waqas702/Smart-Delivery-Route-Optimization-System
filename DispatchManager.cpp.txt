#include "DispatchManager.h"
#include <iostream>
using namespace std;

ParcelQueue::ParcelQueue()
{
    frontNode = 0;
    rearNode = 0;
    count = 0;
}

ParcelQueue::~ParcelQueue()
{
    while (!isEmpty())
        dequeue();
}

void ParcelQueue::enqueue(Parcel* parcel)
{
    QueueNode* node = new QueueNode;
    node->parcel = parcel;
    node->next = 0;

    if (rearNode == 0)
        frontNode = rearNode = node;
    else
    {
        rearNode->next = node;
        rearNode = node;
    }

    count++;
}

void ParcelQueue::enqueueFront(Parcel* parcel)
{
    QueueNode* node = new QueueNode;
    node->parcel = parcel;
    node->next = frontNode;
    frontNode = node;

    if (rearNode == 0)
        rearNode = node;

    count++;
}

Parcel* ParcelQueue::dequeue()
{
    if (frontNode == 0)
        return 0;

    QueueNode* temp = frontNode;
    Parcel* parcel = temp->parcel;
    frontNode = frontNode->next;

    if (frontNode == 0)
        rearNode = 0;

    delete temp;
    count--;

    return parcel;
}

Parcel* ParcelQueue::peek()
{
    if (frontNode == 0)
        return 0;

    return frontNode->parcel;
}

bool ParcelQueue::isEmpty()
{
    return frontNode == 0;
}

int ParcelQueue::size()
{
    return count;
}

void ParcelQueue::display()
{
    QueueNode* current = frontNode;

    while (current != 0)
    {
        cout << current->parcel->trackingID << " -> ";
        current = current->next;
    }

    cout << "NULL\n";
}

bool MaxHeap::comesFirst(HeapEntry a, HeapEntry b)
{
    if (a.priority != b.priority)
        return a.priority > b.priority;

    return a.arrivalOrder < b.arrivalOrder;
}

MaxHeap::MaxHeap()
{
    capacity = 5;
    count = 0;
    entries = new HeapEntry[capacity];
}

MaxHeap::MaxHeap(const MaxHeap& other)
{
    capacity = other.capacity;
    count = other.count;
    entries = new HeapEntry[capacity];

    for (int i = 0; i < count; i++)
        entries[i] = other.entries[i];
}

MaxHeap::~MaxHeap()
{
    delete[] entries;
}

MaxHeap& MaxHeap::operator=(const MaxHeap& other)
{
    if (this != &other)
    {
        delete[] entries;
        capacity = other.capacity;
        count = other.count;
        entries = new HeapEntry[capacity];

        for (int i = 0; i < count; i++)
            entries[i] = other.entries[i];
    }

    return *this;
}

void MaxHeap::grow()
{
    capacity = capacity * 2;
    HeapEntry* temp = new HeapEntry[capacity];

    for (int i = 0; i < count; i++)
        temp[i] = entries[i];

    delete[] entries;
    entries = temp;
}

void MaxHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (comesFirst(entries[index], entries[parent]))
        {
            HeapEntry temp = entries[index];
            entries[index] = entries[parent];
            entries[parent] = temp;
            index = parent;
        }
        else
            break;
    }
}

void MaxHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        int best = index;

        if (left < count && comesFirst(entries[left], entries[best]))
            best = left;

        if (right < count && comesFirst(entries[right], entries[best]))
            best = right;

        if (best == index)
            break;

        HeapEntry temp = entries[index];
        entries[index] = entries[best];
        entries[best] = temp;
        index = best;
    }
}

void MaxHeap::insert(Parcel* parcel)
{
    if (count == capacity)
        grow();

    entries[count].parcel = parcel;
    entries[count].priority = parcel->priority;
    entries[count].arrivalOrder = parcel->arrivalOrder;
    count++;
    heapifyUp(count - 1);
}

Parcel* MaxHeap::extractTop()
{
    if (count == 0)
        return 0;

    Parcel* result = entries[0].parcel;
    entries[0] = entries[count - 1];
    count--;

    if (count > 0)
        heapifyDown(0);

    return result;
}

Parcel* MaxHeap::peek()
{
    if (count == 0)
        return 0;

    return entries[0].parcel;
}

bool MaxHeap::isEmpty()
{
    return count == 0;
}

int MaxHeap::size()
{
    return count;
}

void MaxHeap::display()
{
    MaxHeap copy(*this);

    while (!copy.isEmpty())
    {
        Parcel* p = copy.extractTop();
        cout << p->trackingID << " (priority " << p->priority << ") -> ";
    }

    cout << "END\n";
}

DispatchManager::DispatchManager()
{
    arrivalCounter = 0;
}

void DispatchManager::addNormalRequest(Parcel* parcel)
{
    parcel->arrivalOrder = arrivalCounter++;
    normalQueue.enqueue(parcel);
}

void DispatchManager::addUrgentRequest(Parcel* parcel)
{
    parcel->arrivalOrder = arrivalCounter++;
    urgentHeap.insert(parcel);
}

Parcel* DispatchManager::processNextDelivery(bool& wasUrgent)
{
    Parcel* parcel = 0;

    if (!urgentHeap.isEmpty())
    {
        wasUrgent = true;
        parcel = urgentHeap.extractTop();
    }
    else
    {
        wasUrgent = false;
        parcel = normalQueue.dequeue();
    }

    if (parcel != 0)
        parcel->status = PROCESSED;

    return parcel;
}

void DispatchManager::restoreProcessed(Parcel* parcel, bool wasUrgent)
{
    if (wasUrgent)
        urgentHeap.insert(parcel);
    else
        normalQueue.enqueueFront(parcel);
}

void DispatchManager::displayPendingDeliveries()
{
    cout << "\nNormal queue (FIFO): ";
    normalQueue.display();

    cout << "Urgent heap (priority order): ";
    urgentHeap.display();
}