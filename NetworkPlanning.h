#ifndef NETWORKPLANNING_H
#define NETWORKPLANNING_H

#include "CityNetwork.h"
// Module 8: builds the minimum spanning tree of the city network
class NetworkPlanning
{
public:
    // Prim's algorithm starting from the location with index 'start'
    void generateMinimumNetwork(CityGraph& graph, int start);
};

#endif