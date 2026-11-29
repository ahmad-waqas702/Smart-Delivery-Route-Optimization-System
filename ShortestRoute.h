#ifndef SHORTESTROUTE_H
#define SHORTESTROUTE_H

#include "CityNetwork.h"

class ShortestRoute
{
public:
    void findShortestRoute(CityGraph& graph, int source, int destination);
};

#endif