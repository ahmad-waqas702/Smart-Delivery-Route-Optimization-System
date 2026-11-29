#ifndef CITYGRAPH_H
#define CITYGRAPH_H

#include <string>
using namespace std;

struct Edge
{
    int destination;
    int weight;
    Edge* next;
};

//Implementing Graph of city using Locations already stored in txt file 
class CityGraph
{
private:
    string* names;
    Edge** heads;
    int** matrix;
    int vertexCount;
    int capacity;

    void grow();

public:
    CityGraph();
    bool addLocation(string name); 
    bool addRoad(string from, string to, int weight);
    int getIndex(string name);
    string getName(int index);
    int getVertexCount();
    Edge* getEdges(int index);
    int getWeight(int from, int to);
    void display();
    bool loadFromFile(string fileName);
    ~CityGraph();
};

#endif