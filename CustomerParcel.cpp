#include "CustomerParcel.h"

#include<iostream>

CustomerList::CustomerList()
{
    head = nullptr;
}

bool CustomerList::addCustomer(int id, string name, string phone, string address)
{
    if (findCustomer(id) != nullptr)
    {
        return false;
    }

    Customer* node = new Customer;
    node->customerID = id;
    node->CustomerName=name;
    node->CustomerPhone=phone;
    node->CustomerAddress=address;
    node->next = head;
    head = node;

    return true;
}

Customer* CustomerList::findCustomer(int id)
{
    Customer* current = head;

    while (current != nullptr)
    {
        if (current->customerID == id)
        {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
void CustomerList::displayAll()
{
    Customer* current = head;

    if (current == nullptr)
    {
        cout << "No customers registered.\n";
        return;
    }

    while (current != nullptr)
    {
        cout << "\nCustomer ID: " << current->customerID;
        cout << "\nName: " << current->CustomerName;
        cout << "\nPhone: " << current->CustomerPhone;
        cout << "\nAddress: " << current->CustomerAddress << "\n";
        current = current->next;
    }
}

CustomerList::~CustomerList()
{
    Customer* current = head;

    while (current != nullptr)
    {
        Customer* temp = current;
        current = current->next;
        delete temp;
    }
}

ParcelHashTable::ParcelHashTable()
{
    capacity = 11;
    count = 0;
    table = new Parcel*[capacity];
    state = new int[capacity];

    for (int i = 0; i < capacity; i++)
    {
        table[i] = nullptr;
        state[i] = 0;
    }
}

ParcelHashTable::~ParcelHashTable()
{
    for (int i = 0; i < capacity; i++)
    {
        if (state[i] == 1)
        {
            delete table[i];
        }
    }

    delete[] table;
    delete[] state;
}

//Returning index to store parcel

int ParcelHashTable::hashFunction(int id)
{
    if (id < 0)
    {
        id = -id;
    }
    return id % capacity;
}

// Inserting exsiting parcel to hashtable
bool ParcelHashTable::insertExisting(Parcel* parcel)
{
    int index = hashFunction(parcel->trackingID);

    for (int i = 0; i < capacity; i++)
    {
        int position = (index + i) % capacity;

        if (state[position] != 1)
        {
            table[position] = parcel;
            state[position] = 1;
            count++;
            return true;
        }
    }
    return false;
}
 // Rehashing the oldtable
void ParcelHashTable::rehash()
{
    Parcel** oldTable = table;
    int* oldState = state;
    int oldCapacity = capacity;

    capacity = capacity * 2 + 1;         
    table = new Parcel*[capacity];
    state = new int[capacity];

    for (int i = 0; i < capacity; i++)
    {
        table[i] = 0;
        state[i] = 0;
    }

    count = 0;

    for (int i = 0; i < oldCapacity; i++)
    {
        if (oldState[i] == 1)
        {
            insertExisting(oldTable[i]);
        }
    }

    delete[] oldTable;
    delete[] oldState;
}

bool ParcelHashTable::insertParcel(Parcel* parcel)
{
    if (searchParcel(parcel->trackingID) !=nullptr)
    {
        return false;
    }
    if ((count + 1) * 100 / capacity > 70)
    {
        rehash();
    }

    return insertExisting(parcel);
}

//Search the existing parcel
Parcel* ParcelHashTable::searchParcel(int trackingID, int* probes)
{
    int index = hashFunction(trackingID);
    int checked = 0;  // using for number of prob

    for (int i = 0; i < capacity; i++)
    {
        int position = (index + i) % capacity;
        checked++;

        if (state[position] == 0)
        {
            if (probes != nullptr)
            {
                *probes = checked;
            }
            return nullptr;
        }
        if (state[position] == 1 && table[position]->trackingID == trackingID)
        {
            if (probes != nullptr)
            {
                *probes = checked;
            }
            return table[position];
        }
    }

    if (probes != nullptr)
    {
        *probes = checked;
    }
    return nullptr;
}

//Display table Data 
void ParcelHashTable::displayAllParcels()
{
    bool found = false;
    cout<<"\nParcel Record HashTable=============\n"<<endl;
    for (int i = 0; i < capacity; i++)
    {
        if (state[i] == 1)
        {
            Parcel* p = table[i];
            found = true;
            cout<<"\n--------------------------------------------"<<endl;
            cout<<i+1<<" # "<<endl;
            cout << "\nTracking ID: " << p->trackingID;
            cout << "\nCustomer ID: " << p->customerID;
            cout << "\nSource: " << p->source;
            cout << "\nDestination: " << p->destination;
            cout << "\nWeight: " << p->weight;
            cout << "\nPriority: " << p->priority;
            cout << "\nStatus: " << p->status << endl;
        }
    }

    if (!found)
    {
        cout << "No parcel records found.\n";
    }
}
//return number of parcels in table
int ParcelHashTable::getCount()
{
    return count;
}