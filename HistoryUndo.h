#pragma once
#ifndef HISTORYUNDO_H
#define HISTORYUNDO_H
// Operation types saved in the undo stack
const int PROCESS_OPERATION = 1;
const int DELIVER_OPERATION = 2;
// One record of the delivery history (node of a doubly linked list)
struct HistoryNode
{
    int trackingID;
    int finalStatus;    // status after the operation (0 pending, 1 processed, 2 delivered)
    int sequence;       // record number: 1, 2, 3...
    HistoryNode* prev;  // link to the older record
    HistoryNode* next;  // link to the newer record
};

// Doubly linked list: stores the history, can be shown forward or backward
class HistoryList
{
private:
    HistoryNode* head;  // oldest record
    HistoryNode* tail;  // newest record
    int count;

public:
    HistoryList();
    ~HistoryList();
    void addRecord(int id, int status);  // add at the end
    void removeLast();                   // delete the newest record (used by undo)
    void displayForward();               // oldest -> newest
    void displayBackward();              // newest -> oldest
    int size();
};

// Everything needed to reverse one operation
struct UndoAction
{
    int trackingID;
    int operationType;   // PROCESS_OPERATION or DELIVER_OPERATION
    int previousStatus;  // status to restore on undo
    int newStatus;
    bool urgent;         // was it taken from the urgent heap?
};

// Node of the linked stack
struct UndoNode
{
    UndoAction action;
    UndoNode* next;
};

// Stack (LIFO) built with a linked list: the last operation is undone first
class UndoStack
{
private:
    UndoNode* topNode;

public:
    UndoStack();
    ~UndoStack();
    void push(UndoAction action);      // add on top
    bool pop(UndoAction& action);      // remove from top, false if empty
    bool peek(UndoAction& action);     // look at top without removing
    bool isEmpty();
};

#endif