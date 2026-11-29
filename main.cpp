#include "CustomerParcel.h"
#include "DispatchManager.h"
#include "HistoryUndo.h"
#include "ParcelTrees.h"
#include "CityNetwork.h"
#include "NetworkExploration.h"
#include "ShortestRoute.h"
#include "NetworkPlanning.h"
#include <iostream>
#include <string>

// Source files are included here so that "g++ main.cpp -o main" builds the whole project
#include "CustomerParcel.cpp"
#include "DispatchManager.cpp"
#include "HistoryUndo.cpp"
#include "ParcelTrees.cpp"
#include "CityNetwork.cpp"
#include "NetworkExploration.cpp"
#include "ShortestRoute.cpp"
#include "NetworkPlanning.cpp"
using namespace std;

// Holds one object of every module, so system.h needs no other includes
class SystemData 
{
public:
    CustomerList customers;         // Module 1: linked list
    ParcelHashTable parcels;        // Module 1: hash table (owns the parcels)
    DispatchManager dispatch;       // Module 2: queue + heap
    HistoryList history;            // Module 3: doubly linked list
    UndoStack undo;                 // Module 3: stack
    ParcelTrees trees;              // Module 4: BST + AVL
    CityGraph graph;                // Module 5: adjacency list + matrix
    NetworkExploration exploration; // Module 6: BFS / DFS
    ShortestRoute shortest;         // Module 7: Dijkstra
    NetworkPlanning planning;       // Module 8: Prim
    int customerCount;              // counts customers for the statistics
};

// Reads a full line (with spaces) into a string
static void readLine(const char* message, string& value) 
{
    cout << message;
    cin >> ws;                  // skip leftover newline
    getline(cin, value);
    if (!value.empty() && value[value.size() - 1] == '\r')  // remove Windows '\r'
        value.erase(value.size() - 1);
}

// Returns true if the last input failed (e.g. letters instead of a number) and recovers cin
static bool failedInput() 
{
    if (cin)
        return false;
    cin.clear();                // reset the error state
    cin.ignore(10000, '\n');    // throw away the bad input
    cout << "Invalid input.\n";
    return true;
}

// Prints the status number as text
static void showStatus(int status) 
{
    if (status == PENDING)
        cout << "PENDING";
    else if (status == PROCESSED)
        cout << "PROCESSED";
    else
        cout << "DELIVERED";
}

// Prints all details of one parcel
static void printParcel(Parcel* p) 
{
    if (p == 0)
        return;
    cout << "\nTracking ID: " << p->trackingID;
    cout << "\nCustomer ID: " << p->customerID;
    cout << "\nSource: " << p->source;
    cout << "\nDestination: " << p->destination;
    cout << "\nWeight: " << p->weight;
    cout << "\nPriority: " << p->priority;
    cout << "\nStatus: ";
    showStatus(p->status);
    cout << "\n";
}

// Main menu loop
int main()
{
    SystemData* data = new SystemData;
    data->customerCount = 0;
    // load the sample city network from the file
    if (!data->graph.loadFromFile("Location.txt"))
        cout << "Warning: Location.txt could not be loaded. Use options 19 and 20 to add locations and roads.\n";

    int choice = -1;
    do {
        cout << "\n========== ROUTEWISE DELIVERY SYSTEM ==========\n";
        cout << "1. Register Customer\n";
        cout << "2. Register Parcel\n";
        cout << "3. Search Parcel\n";
        cout << "4. Add Normal Delivery Request\n";
        cout << "5. Add Urgent Delivery Request\n";
        cout << "6. Process Next Delivery\n";
        cout << "7. Display Delivery History\n";
        cout << "8. Undo Last Operation\n";
        cout << "9. Display Pending Deliveries\n";
        cout << "10. Display Parcel Records\n";
        cout << "11. Display City Network\n";
        cout << "12. BFS Traversal\n";
        cout << "13. DFS Traversal\n";
        cout << "14. Find Shortest Route\n";
        cout << "15. Generate Minimum Network (Prim)\n";
        cout << "16. Compare BST and AVL\n";
        cout << "17. System Statistics\n";
        cout << "18. Mark Parcel as Delivered\n";
        cout << "19. Add Location\n";
        cout << "20. Add Road\n";
        cout << "21. Display Customers\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        // a non-number (or end of input) must not crash or loop forever
        if (!(cin >> choice)) 
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            choice = -1;
            continue;
        }
        // ---- 1: register customer ----
        if (choice == 1) 
        {
            int id = 0;
            string name, phone, address;
            cout << "Customer ID: ";
            cin >> id;
            if (failedInput())
                continue;
            readLine("Name: ", name);
            readLine("Phone: ", phone);
            readLine("Address: ", address);
            if (data->customers.addCustomer(id, name, phone, address))
            {
                data->customerCount++;
                cout << "Customer registered successfully.\n";
            }
            else
                cout << "Customer ID already exists.\n";
            // ---- 2: register parcel ----
        }
        else if (choice == 2) 
        {
            int trackingID = 0, customerID = 0, priority = 0;
            double weight = 0;
            string source, destination;
            cout << "Tracking ID: ";
            cin >> trackingID;
            if (failedInput())
                continue;
            cout << "Customer ID: ";
            cin >> customerID;
            if (failedInput())
                continue;
            // the customer must exist and the tracking ID must be new
            if (data->customers.findCustomer(customerID) == 0)
            {
                cout << "Customer does not exist. Register customer first.\n";
                continue;
            }
            if (data->parcels.searchParcel(trackingID) != 0) 
            {
                cout << "Tracking ID already exists.\n";
                continue;
            }
            readLine("Source: ", source);
            readLine("Destination: ", destination);
            cout << "Weight: ";
            cin >> weight;
            if (failedInput())
                continue;
            cout << "Priority (1-10): ";
            cin >> priority;
            if (failedInput())
                continue;
            if (weight <= 0 || priority < 1 || priority > 10)
            {
                cout << "Invalid weight or priority.\n";
                continue;
            }
            // create the parcel (the hash table will own and delete it)
            Parcel* p = new Parcel;
            p->trackingID = trackingID;
            p->customerID = customerID;
            p->source = source;
            p->destination = destination;
            p->weight = weight;
            p->priority = priority;
            p->status = PENDING;
            p->arrivalOrder = -1;       // -1 = not in the dispatch system yet
            if (data->parcels.insertParcel(p)) {
                data->trees.insert(p);  // also add to BST and AVL
                cout << "Parcel registered successfully.\n";
            }
            else 
            {
                delete p;
                cout << "Could not register parcel.\n";
            }
            // ---- 3: search parcel using the hash table ----
        }
        else if (choice == 3) 
        {
            int id = 0, probes = 0;
            cout << "Enter tracking ID: ";
            cin >> id;
            if (failedInput())
                continue;
            Parcel* p = data->parcels.searchParcel(id, &probes);
            if (p == 0)
                cout << "Parcel not found.\n";
            else
                printParcel(p);
            cout << "Hash table probes: " << probes << "\n";
            // ---- 4 / 5: add normal (queue) or urgent (heap) request ----
        }
        else if (choice == 4 || choice == 5) 
        {
            int id = 0;
            cout << "Enter tracking ID: ";
            cin >> id;
            if (failedInput())
                continue;
            Parcel* p = data->parcels.searchParcel(id);
            if (p == 0)
                cout << "Parcel not found.\n";
            else if (p->status != PENDING || p->arrivalOrder != -1)     // already requested
                cout << "Parcel is already in the dispatch process or is not pending.\n";
            else if (choice == 4) 
            {
                data->dispatch.addNormalRequest(p);
                cout << "Normal request added.\n";
            }
            else
            {
                data->dispatch.addUrgentRequest(p);
                cout << "Urgent request added.\n";
            }
            // ---- 6: process next delivery (urgent first, then normal) ----
        }
        else if (choice == 6)
        {
            bool urgent = false;
            Parcel* p = data->dispatch.processNextDelivery(urgent);
            if (p == 0)
                cout << "No pending delivery requests.\n";
            else 
            {
                // save how to reverse this operation, then record it in the history
                UndoAction action;
                action.trackingID = p->trackingID;
                action.operationType = PROCESS_OPERATION;
                action.previousStatus = PENDING;
                action.newStatus = PROCESSED;
                action.urgent = urgent;
                data->undo.push(action);
                data->history.addRecord(p->trackingID, PROCESSED);
                cout << "Processed parcel: " << p->trackingID;
                cout << (urgent ? " (urgent)\n" : " (normal)\n");
            }
            // ---- 7: show history forward or backward ----
        }
        else if (choice == 7) 
        {
            int direction = 0;
            cout << "\n1. Forward history\n2. Backward history\nChoice: ";
            cin >> direction;
            if (failedInput())
                continue;
            if (direction == 2)
                data->history.displayBackward();
            else
                data->history.displayForward();
            // ---- 8: undo the most recent operation ----
        }
        else if (choice == 8)
        {
            UndoAction action;
            if (!data->undo.pop(action))
                cout << "Nothing to undo.\n";
            else 
            {
                Parcel* p = data->parcels.searchParcel(action.trackingID);
                if (p == 0)
                    cout << "Parcel record not found. Undo skipped.\n";
                else 
                {
                    p->status = action.previousStatus;      // restore old status
                    data->history.removeLast();             // remove its history record
                    if (action.operationType == PROCESS_OPERATION) 
                    {
                        // put the parcel back in the queue or heap
                        data->dispatch.restoreProcessed(p, action.urgent);
                        cout << "Processing operation undone. Parcel returned to pending requests.\n";
                    }
                    else
                        cout << "Delivery undone. Parcel status restored to PROCESSED.\n";
                }
            }
            // ---- 9, 10, 11: display options ----
        }
        else if (choice == 9)
        {
            data->dispatch.displayPendingDeliveries();
        }
        else if (choice == 10) 
        {
            data->parcels.displayAllParcels();
        }
        else if (choice == 11) 
        {
            data->graph.display();
            // ---- 12 / 13 / 14: BFS, DFS, shortest route (all need source and destination) ----
        }
        else if (choice == 12 || choice == 13 || choice == 14)
        {
            string sourceName, destinationName;
            readLine("Source location: ", sourceName);
            readLine("Destination location: ", destinationName);
            int source = data->graph.getIndex(sourceName);             // name -> index
            int destination = data->graph.getIndex(destinationName);
            if (source == -1 || destination == -1)
                cout << "Location not found. Check spelling or load the location dataset.\n";
            else if (choice == 12)
                data->exploration.bfsTraversal(data->graph, source, destination);
            else if (choice == 13)
                data->exploration.dfsTraversal(data->graph, source, destination);
            else
                data->shortest.findShortestRoute(data->graph, source, destination);
            // ---- 15: minimum spanning tree (Prim) ----
        }
        else if (choice == 15)
        {
            string startName;
            readLine("Starting location (Warehouse recommended): ", startName);
            int start = data->graph.getIndex(startName);
            if (start == -1)
                cout << "Location not found.\n";
            else
                data->planning.generateMinimumNetwork(data->graph, start);
            // ---- 16: compare BST and AVL ----
        }
        else if (choice == 16) 
        {
            data->trees.compareTrees();
            // ---- 17: statistics ----
        }
        else if (choice == 17)
        {
            cout << "\nTotal customers: " << data->customerCount << "\n";
            cout << "Total parcels: " << data->parcels.getCount() << "\n";
            cout << "Total locations: " << data->graph.getVertexCount() << "\n";
            cout << "History records: " << data->history.size() << "\n";
            data->trees.displayBST();
            data->trees.displayAVL();
            // ---- 18: mark a processed parcel as delivered ----
        }
        else if (choice == 18) 
        {
            int id = 0;
            cout << "Enter tracking ID: ";
            cin >> id;
            if (failedInput())
                continue;
            Parcel* p = data->parcels.searchParcel(id);
            if (p == 0)
                cout << "Parcel not found.\n";
            else if (p->status != PROCESSED)    // only PROCESSED parcels can be delivered
                cout << "Parcel must be PROCESSED first (it is still pending or already delivered).\n";
            else 
            {
                // save how to reverse this, then change the status and log it
                UndoAction action;
                action.trackingID = p->trackingID;
                action.operationType = DELIVER_OPERATION;
                action.previousStatus = PROCESSED;
                action.newStatus = DELIVERED;
                action.urgent = false;
                data->undo.push(action);
                p->status = DELIVERED;
                data->history.addRecord(p->trackingID, DELIVERED);
                cout << "Parcel " << p->trackingID << " marked as delivered.\n";
            }
            // ---- 19: add a new location to the graph ----
        }
        else if (choice == 19)
        {
            string name;
            readLine("New location name: ", name);
            if (name.empty())
                cout << "Invalid location name.\n";
            else if (data->graph.addLocation(name))
                cout << "Location added successfully.\n";
            else
                cout << "Location already exists.\n";
            // ---- 20: add a road between two existing locations ----
        }
        else if (choice == 20) 
        {
            string from, to;
            int weight = 0;
            readLine("First location: ", from);
            readLine("Second location: ", to);
            cout << "Distance (km): ";
            cin >> weight;
            if (failedInput())
                continue;
            if (data->graph.getIndex(from) == -1 || data->graph.getIndex(to) == -1)
                cout << "Location not found. Add the location first.\n";
            else if (weight <= 0)
                cout << "Distance must be a positive number.\n";
            else if (data->graph.addRoad(from, to, weight))
                cout << "Road added successfully.\n";
            else
                cout << "Road not added. It already exists or both locations are the same.\n";
            // ---- 21: show all customers ----
        }
        else if (choice == 21)
        {
            data->customers.displayAll();
        }
        else if (choice != 0) 
        {
            cout << "Invalid menu choice.\n";
        }
    } while (choice != 0);
    cout << "Thank you for using RouteWise.\n";
    delete data;
    return 0;
}
