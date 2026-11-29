#include "NetworkExploration.h"
#include <iostream>
using namespace std;

void NetworkExploration::bfsTraversal(CityGraph& graph, int source, int destination)
{
    int count = graph.getVertexCount();

    if (source < 0 || source >= count || destination < 0 || destination >= count)
    {
        cout << "Invalid source or destination.\n";
        return;
    }

    bool* visited = new bool[count];
    int* queue = new int[count];
    int* order = new int[count];

    for (int i = 0; i < count; i++)
        visited[i] = false;

    int front = 0;
    int rear = 0;
    int orderCount = 0;

    visited[source] = true;
    queue[rear++] = source;

    while (front < rear)
    {
        int current = queue[front++];
        order[orderCount++] = current;

        Edge* edge = graph.getEdges(current);

        while (edge != 0)
        {
            int next = edge->destination;

            if (!visited[next])
            {
                visited[next] = true;
                queue[rear++] = next;
            }

            edge = edge->next;
        }
    }

    cout << "BFS: ";

    for (int i = 0; i < orderCount; i++)
    {
        cout << graph.getName(order[i]);

        if (i < orderCount - 1)
            cout << " -> ";
    }

    cout << "\nDestination is " << (visited[destination] ? "reachable.\n" : "not reachable.\n");

    delete[] visited;
    delete[] queue;
    delete[] order;
}

void NetworkExploration::dfsTraversal(CityGraph& graph, int source, int destination)
{
    int count = graph.getVertexCount();

    if (source < 0 || source >= count || destination < 0 || destination >= count)
    {
        cout << "Invalid source or destination.\n";
        return;
    }

    bool* visited = new bool[count];
    int* stack = new int[count];
    int* order = new int[count];

    for (int i = 0; i < count; i++)
        visited[i] = false;

    int top = -1;
    int orderCount = 0;
    stack[++top] = source;

    while (top != -1)
    {
        int current = stack[top--];

        if (!visited[current])
        {
            visited[current] = true;
            order[orderCount++] = current;

            Edge* edge = graph.getEdges(current);

            while (edge != 0)
            {
                if (!visited[edge->destination])
                    stack[++top] = edge->destination;

                edge = edge->next;
            }
        }
    }

    cout << "DFS: ";

    for (int i = 0; i < orderCount; i++)
    {
        cout << graph.getName(order[i]);

        if (i < orderCount - 1)
            cout << " -> ";
    }

    cout << "\nDestination is " << (visited[destination] ? "reachable.\n" : "not reachable.\n");

    delete[] visited;
    delete[] stack;
    delete[] order;
}