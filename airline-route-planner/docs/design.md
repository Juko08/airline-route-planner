# Airline Route Planner – Design

## 1. Purpose

The goal of this project is to make a simple Airline Route Planner using C++. The program uses airports and direct flights to make a weighted graph. A user can view airports, check direct flights, find the shortest route, check if a route exists, see reachable airports, and view network statistics.

## 2. Airport Representation

I use a vector to store the airport codes and names. Each airport has an index in the vector. The program uses the airport code to find its index.

The airports are SAN (San Diego), LAX (Los Angeles), SFO (San Francisco), LAS (Las Vegas), PHX (Phoenix), DEN (Denver), DFW (Dallas/Fort Worth), SEA (Seattle), ORD (Chicago), ATL (Atlanta), JFK (New York), and MIA (Miami).

## 3. Flight Representation

I use a `Flight` struct with two values: `destination`, which is the index of the connected airport, and `distance`, which is the distance in miles. All distances are positive. Flights go both ways, so adding a flight also adds the reverse connection.

## 4. Graph Representation

The graph uses an adjacency list: `vector<vector<Flight>> graph`. Each airport has a list of the airports it connects to and the distance for each connection. I chose this because the program only needs to store flights that exist. The network has 12 airports and 22 direct connections.

## 5. Finding Airport Codes

The `findAirportIndex()` function checks the airport vector for a matching code. It returns the index if it finds one and returns `-1` if the code is not in the list. This keeps the lookup simple without needing a hash table.

## 6. Finding the Shortest Route

I use Dijkstra's algorithm with a min-priority queue. The queue removes the airport with the smallest known distance first. The program starts the first airport at distance zero, checks its neighbors, and updates a distance when it finds a shorter route. Updated distances are added to the queue. If an old queue entry is larger than the current distance, it is skipped.

## 7. Checking Routes with DFS

I use recursive depth-first search (DFS) to check if one airport can reach another and to display reachable airports. A visited vector keeps track of airports that have already been checked. This prevents the search from going in circles when the graph has cycles.

## 8. Rebuilding the Shortest Route

A parent vector stores the previous airport on the shortest route. After Dijkstra's algorithm finds the destination, the program follows the parent values back to the starting airport. It reverses that list to show the route in the correct order and prints the total distance.

## 9. Main Functions

- `buildGraph()` adds the flight connections.
- `findAirportIndex()` finds an airport from its code.
- `displayAirports()` shows all airports.
- `displayDirectFlights()` shows flights from one airport.
- `findShortestRoute()` runs Dijkstra's algorithm and prints the route.
- `dfsReachable()` checks if a destination can be reached.
- `checkRouteExists()` gets the airport codes and calls DFS.
- `dfsDisplay()` prints airports during recursive DFS.
- `displayReachable()` starts the reachable-airports search.
- `displayStatistics()` calculates the network statistics.
- `displayMenu()` prints the menu.

## 10. Input Checking

The program checks airport codes before using their indexes. If a code is not found, it prints an error instead of using an invalid index. It also handles the same starting and ending airport, routes that cannot be reached, and invalid menu choices.

## Conclusion

The program uses an adjacency list for the graph, a min-priority queue for Dijkstra's algorithm, and recursive DFS for checking connections. I split the program into functions so each part has one job and the code is easier to follow.
