# Airline Route Planner

## Project Description

This is a terminal-based C++ program that represents an airline network as a weighted graph. It lets a user view airports, check direct flights, find the shortest route, check whether a route exists, display reachable airports, and view network statistics.

The flight distances are sample values for this class project. They are not current airline schedules.

## How to Compile and Run

You need a C++ compiler that supports C++11 or newer.

Using g++:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o airline_route_planner
./airline_route_planner
```

On Windows with MinGW, run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o airline_route_planner.exe
./airline_route_planner.exe
```

## Airport Network

The program uses 12 airports: SAN, LAX, SFO, LAS, PHX, DEN, DFW, SEA, ORD, ATL, JFK, and MIA. It has 22 bidirectional direct flight connections.

## Main Features

1. Display all airports.
2. Display direct flights from an airport.
3. Find the shortest route between two airports.
4. Check whether a route exists between two airports.
5. Display reachable airports.
6. Display network statistics.
7. Exit the program.

## Data Structures and Algorithms

- `vector` stores airports and the adjacency list.
- `Flight` stores a connected airport index and flight distance.
- `priority_queue` is configured as a min-heap for Dijkstra's algorithm.
- Dijkstra's algorithm finds the shortest distance route.
- Recursive depth-first search checks reachability and displays reachable airports.
- A parent vector is used to rebuild the shortest route.

## Known Limitations

The distances are made-up sample values for this assignment. The program does not use live flight information, schedules, ticket prices, or airline reservations. The sample network is connected, so unreachable-route behavior needs a temporary disconnected graph to test it.

## References

- Course material: Binary Heaps – https://d-khan.github.io/cisc-courses/data-structures/lectures/binary-heaps/
- Course material: Graphs – https://d-khan.github.io/cisc-courses/data-structures/lectures/graphs/
- Course material: Recursions – https://d-khan.github.io/cisc-courses/data-structures/lectures/recursions/
- Course material: Space Constraints – https://d-khan.github.io/cisc-courses/data-structures/lectures/space-constraints/
- C++ reference: `std::vector` – https://en.cppreference.com/w/cpp/container/vector
- C++ reference: `std::priority_queue` – https://en.cppreference.com/w/cpp/container/priority_queue
- C++ reference: `std::numeric_limits` – https://en.cppreference.com/w/cpp/types/numeric_limits

These are the course and technical references listed for the project. Review the materials you use and make sure the references match what you actually consulted.
