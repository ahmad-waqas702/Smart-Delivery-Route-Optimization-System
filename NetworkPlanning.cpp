#include "NetworkPlanning.h"
#include <iostream>
using namespace std;

// Prim's algorithm: keep adding the cheapest road that connects a new location
void NetworkPlanning::generateMinimumNetwork(CityGraph& graph, int start)
{
    const int INF = 1000000000;     // "infinity" = not connected yet
    int count = graph.getVertexCount();

    if (count == 0 || start < 0 || start >= count)
    {
        cout << "Invalid starting location.\n";
        return;
    }

    int* key = new int[count];      // cheapest road found so far to reach each location
    int* parent = new int[count];   // location we connect to (-1 = none)
    bool* inTree = new bool[count]; // already added to the network?

    for (int i = 0; i < count; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        inTree[i] = false;
    }

    key[start] = 0;                 // start from the chosen location

    for (int step = 0; step < count; step++)
    {
        // 1) pick the outside location with the smallest key
        int u = -1;
        int smallest = INF;

        for (int i = 0; i < count; i++)
        {
            if (!inTree[i] && key[i] < smallest)
            {
                smallest = key[i];
                u = i;
            }
        }

        if (u == -1)                // remaining locations are unreachable
            break;

        inTree[u] = true;           // add it to the network

        // 2) update its neighbours using the adjacency list
        Edge* edge = graph.getEdges(u);

        while (edge != 0)
        {
            int v = edge->destination;

            if (!inTree[v] && edge->weight < key[v])    // cheaper connection found
            {
                key[v] = edge->weight;
                parent[v] = u;
            }

            edge = edge->next;
        }
    }

    int selected = 0;   // number of roads chosen
    int total = 0;      // total cost

    cout << "\nMinimum Spanning Tree connections:\n";

    // every location with a parent is joined to the network by one chosen road
    for (int i = 0; i < count; i++)
    {
        if (parent[i] != -1)
        {
            cout << graph.getName(parent[i]) << " -- "
                << graph.getName(i) << " : " << key[i] << " km\n";

            selected++;
            total += key[i];
        }
    }
    cout << "Total network cost: " << total << " km\n";
    // a connected graph with 'count' locations needs exactly count - 1 roads
    if (selected < count - 1)
        cout << "Network is disconnected. Only locations reachable from the start are included.\n";
    else
        cout << "All locations are connected.\n";

    delete[] key;
    delete[] parent;
    delete[] inTree;
}