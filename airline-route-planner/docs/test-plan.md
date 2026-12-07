# Airline Route Planner – Test Plan

The tests below use the sample airport network in the program. The actual result column is based on running the program with the listed inputs. All distances are sample project values.

| Test | Input / Action | Expected Result | Actual Result | Pass/Fail |
|---|---|---|---|---|
| Display all airports | Choose 1 | All 12 airport codes and names appear. | All 12 airports displayed. | Pass |
| Direct flights | Choose 2, enter SAN | SAN's direct neighbors and distances appear. | LAX 120, LAS 330, PHX 355 displayed. | Pass |
| Invalid airport | Choose 2, enter ABC | An error message appears. | Airport code not found. | Pass |
| Direct shortest route | Choose 3, enter SAN and LAX | Route is SAN -> LAX, 120 miles. | SAN -> LAX, 120 miles. | Pass |
| Route with multiple flights | Choose 3, enter SAN and ORD | A shortest route with its total distance appears. | SAN -> PHX -> DEN -> ORD, 1,829 miles. | Pass |
| Multiple possible routes | Choose 3, enter SAN and DEN | The route with the smallest total distance is selected. | SAN -> PHX -> DEN, 941 miles. | Pass |
| Better distance found later | Run shortest route from SAN to DEN | A later shorter path replaces the earlier tentative distance. | SAN -> PHX -> DEN, 941 miles; outdated queue entries are skipped. | Pass |
| Same start and destination | Choose 3, enter SAN and SAN | Route contains SAN only and distance is 0. | SAN, 0 miles. | Pass |
| Unreachable destination | Temporarily remove all flights to a test destination, then search | Program reports no route. | Not run on the original connected network; run after disconnecting a test airport. | Needs manual test |
| Route reconstruction | Choose 3, enter SAN and ORD | Airports appear in start-to-destination order. | SAN -> PHX -> DEN -> ORD. | Pass |
| DFS reachable | Choose 4, enter SAN and JFK | Program reports that a route exists. | A route exists between SAN and JFK. | Pass |
| DFS unreachable | Temporarily disconnect a test airport, then check it | Program reports no route. | Not run on the original connected network; run after disconnecting a test airport. | Needs manual test |
| No duplicate reachable airports | Choose 5, enter SAN | Each reachable airport is printed once. | Each of the 12 airports printed once. | Pass |
| Graph cycles | Choose 5, enter SAN | DFS finishes without repeating forever. | DFS finished and visited each airport once. | Pass |
| Network statistics | Choose 6 | Correct counts and distance values appear. | 12 airports, 22 connections, highest degree 4, average degree 3.67, longest 1,730 miles, shortest 120 miles. | Pass |
| Invalid menu choice | Enter 9 | Program displays an invalid-choice message. | Invalid choice message displayed. | Pass |

For the unreachable tests, temporarily remove the relevant connections in `buildGraph()` before running the test. The provided sample network is connected, so it does not have a naturally unreachable airport. These two tests still need to be run with that temporary change before submission. Restore the connections after testing.

## Test Notes

The main network is connected, so the no-route cases need a temporary disconnected test setup. The normal tests use the network exactly as it is provided in `main.cpp`. Before submitting, run the tests on your own computer and update the actual-result and pass/fail columns if your output is different.
