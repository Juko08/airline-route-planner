# Airline Route Planner – Pseudocode

## 1. Build the Graph

1. Make a list of the 12 airports and their codes.
2. Create an empty adjacency list for each airport.
3. For every direct flight:
   - Add the destination and distance to the starting airport's list.
   - Add the reverse connection with the same distance.

## 2. Find an Airport

1. Get an airport code.
2. Change the code to uppercase.
3. Search through the airport list.
4. If the code matches, return its index.
5. If there is no match, return -1.

## 3. Display Direct Flights

1. Ask the user for an airport code.
2. Find its index.
3. If the index is -1, print an error.
4. Otherwise, go through its adjacency list.
5. Print each connected airport and its distance.

## 4. Recursive DFS to Check a Route

Function: `dfsReachable(current, destination, visited)`

1. If current is the destination, return true.
2. Mark current as visited.
3. Go through each direct neighbor.
4. If a neighbor has not been visited, call DFS on that neighbor.
5. If a recursive call returns true, return true.
6. If no path is found, return false.

## 5. Display Reachable Airports

Function: `dfsDisplay(current, visited)`

1. Mark the current airport as visited.
2. Print the current airport.
3. Go through its direct neighbors.
4. For each neighbor that is not visited, call `dfsDisplay` again.
5. Stop when all connected airports have been visited.

## 6. Find the Shortest Route

1. Ask for the starting and destination airport codes.
2. Find both airport indexes. Stop if either code is invalid.
3. Set every distance to infinity.
4. Set the starting airport distance to zero.
5. Create a parent list and set its values to -1.
6. Add the starting airport to a min-priority queue.
7. While the queue is not empty:
   - Remove the airport with the smallest distance.
   - If its queue distance is bigger than its current best distance, skip it because it is outdated.
   - Check each connected airport.
   - Add the flight distance to the current distance.
   - If this gives a shorter distance, update the distance and parent, then add the new entry to the queue.
8. If the destination still has infinity as its distance, print that no route exists.
9. Otherwise, rebuild and print the route.

## 7. Route Reconstruction

1. Start at the destination.
2. Add the current airport to a route list.
3. Move to its parent airport.
4. Repeat until the parent is -1.
5. Reverse the route list.
6. Print the airports from start to destination and print the total distance.

## 8. Network Statistics

1. Count the airports in the airport list.
2. Add the number of neighbors for every airport.
3. Divide that total by two because each two-way connection is stored twice.
4. Find the airport with the most neighbors.
5. Divide the total neighbor count by the number of airports to get the average degree.
6. Check every flight distance to find the longest and shortest flights.
7. Print the results.

## 9. Main Menu

1. Build the graph.
2. Show the menu.
3. Read the user's choice.
4. Call the matching function for choices 1 through 6.
5. Exit when the user chooses 7.
6. If the choice is not valid, print an error and show the menu again.
