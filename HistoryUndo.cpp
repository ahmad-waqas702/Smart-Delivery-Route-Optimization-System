#include "HistoryUndo.h"
#include <iostream>
using namespace std;
// Converts a status number into text for display
static const char* statusText(int status)
{
    if (status == 0)
        return "PENDING";
    if (status == 1)
        return "PROCESSED";
    return "DELIVERED";
}

// ---------- HistoryList (doubly linked list) ----------

HistoryList::HistoryList()
{
    head = 0;
    tail = 0;
    count = 0;
}
// Deletes every node, newest first
HistoryList::~HistoryList()
{
    while (tail != 0)
        removeLast();
}
// Adds a new record at the tail
void HistoryList::addRecord(int id, int status)
{
    HistoryNode* node = new HistoryNode;
    node->trackingID = id;
    node->finalStatus = status;
    node->sequence = count + 1;
    node->prev = tail;
    node->next = 0;
    if (tail == 0)          // list was empty
        head = tail = node;
    else
    {
        tail->next = node;
        tail = node;
    }
    count++;
}

// Removes the newest record
void HistoryList::removeLast()
{
    if (tail == 0)
        return;

    HistoryNode* temp = tail;
    tail = tail->prev;
    if (tail == 0)          // list became empty
        head = 0;
    else
        tail->next = 0;

    delete temp;
    count--;
}
// Walks head -> tail using next
void HistoryList::displayForward()
{
    HistoryNode* current = head;

    if (current == 0)
        cout << "History is empty.\n";
    while (current != 0)
    {
        cout << "Parcel " << current->trackingID
            << " | Status " << statusText(current->finalStatus)
            << " | Record " << current->sequence << "\n";
        current = current->next;
    }
}

// Walks tail -> head using prev
void HistoryList::displayBackward()
{
    HistoryNode* current = tail;
    if (current == 0)
        cout << "History is empty.\n";
    while (current != 0)
    {
        cout << "Parcel " << current->trackingID
            << " | Status " << statusText(current->finalStatus)
            << " | Record " << current->sequence << "\n";
        current = current->prev;
    }
}

int HistoryList::size()
{
    return count;
}
// ---------- UndoStack (linked stack) ----------

UndoStack::UndoStack()
{
    topNode = 0;
}
// Pops everything so all nodes are freed
UndoStack::~UndoStack()
{
    UndoAction action;

    while (pop(action))
    {
    }
}
// New node becomes the top
void UndoStack::push(UndoAction action)
{
    UndoNode* node = new UndoNode;
    node->action = action;
    node->next = topNode;
    topNode = node;
}

// Gives back the top action and deletes its node
bool UndoStack::pop(UndoAction& action)
{
    if (topNode == 0)       // nothing to undo
        return false;

    UndoNode* temp = topNode;
    action = temp->action;
    topNode = topNode->next;
    delete temp;

    return true;
}
// Reads the top action without removing it
bool UndoStack::peek(UndoAction& action)
{
    if (topNode == 0)
        return false;

    action = topNode->action;
    return true;
}
bool UndoStack::isEmpty()
{
    return topNode == 0;
}