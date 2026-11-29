#include "ShortestRoute.h"
#include <iostream>
using namespace std;

void ShortestRoute::findShortestRoute(CityGraph& graph, int source, int destination)
{
    const int INF = 1000000000;
    int count = graph.getVertexCount();

    if (source < 0 || source >= count || destination < 0 || destination >= count)
    {
        cout << "Invalid source or destination.\n";
        return;
    }

    int* dist = new int[count];
    int* parent = new int[count];
    bool* visited = new bool[count];

    for (int i = 0; i < count; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[source] = 0;

    for (int step = 0; step < count; step++)
    {
        int u = -1;
        int smallest = INF;

        for (int i = 0; i < count; i++)
        {
            if (!visited[i] && dist[i] < smallest)
            {
                smallest = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = true;

        if (u == destination)
            break;

        Edge* edge = graph.getEdges(u);

        while (edge != 0)
        {
            int v = edge->destination;

            if (!visited[v] && dist[u] + edge->weight < dist[v])
            {
                dist[v] = dist[u] + edge->weight;
                parent[v] = u;
            }

            edge = edge->next;
        }
    }

    if (dist[destination] == INF)
        cout << "No route exists between these locations.\n";
    else
    {
        int* path = new int[count];
        int pathCount = 0;
        int current = destination;

        while (current != -1)
        {
            path[pathCount++] = current;
            current = parent[current];
        }

        cout << "Route: ";

        for (int i = pathCount - 1; i >= 0; i--)
        {
            cout << graph.getName(path[i]);

            if (i > 0)
                cout << " -> ";
        }

        cout << "\nTotal distance: " << dist[destination] << " km\n";
        delete[] path;
    }

    delete[] dist;
    delete[] parent;
    delete[] visited;
}