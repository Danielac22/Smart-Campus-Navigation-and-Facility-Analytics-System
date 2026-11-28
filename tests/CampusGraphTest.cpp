

#include "../include/CampusGraph.h"
#include <iostream>

using namespace std;

int main() {
    CampusGraph graph;

    graph.loadBuildings("data/buildings.txt");
    graph.loadConnections("data/connections.txt");

    cout << "\n---- CAMPUS GRAPH ----\n";
    graph.displayGraph();

    cout << "\n---- GRAPH STATISTICS ----\n";
    graph.displayGraphStats();

    cout << "\n---- CAMPUS CONNECTIVITY REPORT ----\n";
    graph.connectivityReport();

    cout << "\n---- BFS REACHABILITY ----\n";
    graph.bfsReachable("Library");

    cout << "\n---- BFS ISOLATED BUILDING ----\n";
    graph.bfsReachable("Observatory");

    cout << "\n---- BFS UNKNOWN BUILDING ----\n";
    graph.bfsReachable("Unknown Building");

    cout << "\n---- SHORTEST PATH: SAME BUILDING ----\n";
    graph.shortestPath("Library", "Library");

    cout << "\n---- SHORTEST PATH: CONNECTED BUILDINGS ----\n";
    graph.shortestPath("Library", "Engineering Building");

    cout << "\n---- SHORTEST PATH: TIED ROUTES ----\n";
    graph.shortestPath("Library", "Gym");

    cout << "\n---- SHORTEST PATH: UNKNOWN START ----\n";
    graph.shortestPath("Fake Building", "Library");

    cout << "\n---- SHORTEST PATH: UNKNOWN DESTINATION ----\n";
    graph.shortestPath("Library", "Fake Building");

    cout << "\n---- SHORTEST PATH: DISCONNECTED BUILDINGS ----\n";
    graph.shortestPath("Library", "Observatory");

    return 0;
}
