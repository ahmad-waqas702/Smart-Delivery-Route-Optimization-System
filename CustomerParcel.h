#ifndef CUSTOMERPARCEL_H
#define CUSTOMERPARCEL_H

#include<string>
using namespace std;

struct Customer
{
    int customerID;
    string CustomerName, CustomerPhone, CustomerAddress;
    Customer* next;
};

struct Parcel
{
    int trackingID, customerID;
    string source;
    string destination;
    double weight;
    int priority, status, arrivalOrder;
};

//making customer Queue using linked list
class CustomerList
{
private:
    Customer* head;
public:
    CustomerList();
    
    bool addCustomer(int id, string name, string phone, string address);
    Customer* findCustomer(int id);
    void displayAll();
    ~CustomerList();
};

//making parcel hashtable 

class ParcelHashTable
{
private:
    Parcel** table;
    int* state;
    int capacity;
    int count;

    int hashFunction(int id);
    bool insertExisting(Parcel* parcel);
    void rehash();

public:
    ParcelHashTable();
    ~ParcelHashTable();
    bool insertParcel(Parcel* parcel);
    Parcel* searchParcel(int trackingID, int* probes = nullptr);
    void displayAllParcels();
    int getCount();
};

#endif