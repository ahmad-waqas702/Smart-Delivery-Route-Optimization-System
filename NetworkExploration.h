#ifndef NETWORKEXPLORATION_H
#define NETWORKEXPLORATION_H

#include "CityNetwork.h"

class NetworkExploration
{
public:
    void bfsTraversal(CityGraph& graph, int source, int destination);
    void dfsTraversal(CityGraph& graph, int source, int destination);
};

#endif