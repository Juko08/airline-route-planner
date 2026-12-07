# Airline Route Planner – Complexity Analysis

In this project, V means the number of airports (vertices) and E means the number of direct connections (edges). Since the flights are bidirectional, each connection is stored in two adjacency lists.

## 1. DFS Time Complexity

DFS visits each airport at most once and checks each connection. With an adjacency list, its time complexity is **O(V + E)**. This applies to checking reachability and displaying reachable airports.

## 2. DFS Space Complexity

The visited vector uses **O(V)** space. The recursive calls can also use up to **O(V)** space if the search goes through many airports in a row. The total extra space for DFS is **O(V)**.

The visited vector is needed because a graph can have cycles. Without it, DFS could keep going between the same airports and never finish.

## 3. Dijkstra's Time Complexity

This program uses an adjacency list and a binary-heap priority queue. Dijkstra's algorithm has an expected time complexity of **O((V + E) log V)** with this setup. Each airport and connection is processed, and priority queue operations take logarithmic time. The program may add more than one entry for an airport when it finds a better distance, and it skips old entries when they are removed.

## 4. Binary Heap Operations

- Inserting an item into a binary heap takes **O(log V)** time.
- Removing the item with the smallest priority takes **O(log V)** time.
- Looking at the smallest item at the top takes **O(1)** time.

A priority queue is useful because Dijkstra's algorithm needs to process the airport with the smallest known distance next. A binary heap supports that operation efficiently.

## 5. Adjacency List Space

An adjacency list stores the airports and their connections. Its space complexity is **O(V + E)**. For an undirected graph, each connection is stored twice, but that is still O(V + E).

## 6. Adjacency Matrix Space

An adjacency matrix has one spot for every possible pair of airports. Its space complexity is **O(V²)**, even if most airports do not connect directly.

## 7. Which Graph Structure Fits This Project?

An adjacency list is a better fit for this airline network because it does not have a direct flight between every possible pair of airports. It only stores the connections that exist. An adjacency matrix would use space for all possible pairs, including pairs with no flight.

## 8. If There Are 10,000 Airports

If the airline grows to 10,000 airports but each airport only connects to a small number of other airports, I would keep using an adjacency list. The amount of stored connection information would grow with the number of actual flights. A matrix would need 10,000 × 10,000 spots, which is 100 million spots, even if most of them were empty.

## 9. Extra Memory During Shortest-Path Processing

Dijkstra's algorithm uses a distance vector, a parent vector, and a priority queue. The distance and parent vectors each use O(V) space. The priority queue can also hold entries for airports whose distances were updated. The graph itself uses O(V + E) space.

## Summary

The adjacency list uses **O(V + E)** space, while the adjacency matrix uses **O(V²)** space. DFS takes **O(V + E)** time. Dijkstra's algorithm with an adjacency list and binary heap takes **O((V + E) log V)** time. These choices work well for a network where each airport only has a limited number of direct connections.
