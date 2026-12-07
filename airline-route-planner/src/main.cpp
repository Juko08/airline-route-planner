#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <cctype>
using namespace std;
// Graph Representation
struct Airport {
    string code;
    string name;
};

struct Flight {
    int destination;
    double distance;
};
//Min-heap setup
struct QueueItem {
    double distance;
    int airport;
};

struct CompareDistance {
    bool operator()(const QueueItem& a, const QueueItem& b) const {
        return a.distance > b.distance; // smallest distance comes out first
    }
};
//** */
vector<Airport> airports = {
    {"SAN", "San Diego"}, {"LAX", "Los Angeles"}, {"SFO", "San Francisco"},
    {"LAS", "Las Vegas"}, {"PHX", "Phoenix"}, {"DEN", "Denver"},
    {"DFW", "Dallas/Fort Worth"}, {"SEA", "Seattle"}, {"ORD", "Chicago"},
    {"ATL", "Atlanta"}, {"JFK", "New York"}, {"MIA", "Miami"}
};

vector<vector<Flight>> graph(airports.size());

string upperCode(string code) {
    for (char& ch : code) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return code;
}

int findAirportIndex(const string& code) {
    string wanted = upperCode(code);
    for (int i = 0; i < static_cast<int>(airports.size()); i++) {
        if (airports[i].code == wanted) return i;
    }
    return -1;
}

void addFlight(int from, int to, double distance) {
    graph[from].push_back({to, distance});
    graph[to].push_back({from, distance});
}

void buildGraph() {
    // Distances are sample values for this class project, not flight schedules.
    addFlight(0, 1, 120);  // SAN-LAX
    addFlight(0, 3, 330);  // SAN-LAS
    addFlight(0, 4, 355);  // SAN-PHX
    addFlight(1, 2, 340);  // LAX-SFO
    addFlight(1, 3, 236);  // LAX-LAS
    addFlight(1, 4, 370);  // LAX-PHX
    addFlight(2, 7, 680);  // SFO-SEA
    addFlight(2, 5, 967);  // SFO-DEN
    addFlight(3, 4, 255);  // LAS-PHX
    addFlight(3, 5, 628);  // LAS-DEN
    addFlight(4, 5, 586);  // PHX-DEN
    addFlight(4, 6, 868);  // PHX-DFW
    addFlight(5, 6, 641);  // DEN-DFW
    addFlight(5, 8, 888);  // DEN-ORD
    addFlight(6, 8, 805);  // DFW-ORD
    addFlight(6, 9, 731);  // DFW-ATL
    addFlight(7, 8, 1730); // SEA-ORD
    addFlight(8, 9, 606);  // ORD-ATL
    addFlight(8, 10, 740); // ORD-JFK
    addFlight(9, 10, 760); // ATL-JFK
    addFlight(9, 11, 605); // ATL-MIA
    addFlight(10, 11, 1090);// JFK-MIA
}

void displayAirports() {
    cout << "\nAirport Code   Airport Name\n";
    cout << "------------------------------\n";
    for (const Airport& airport : airports)
        cout << left << setw(15) << airport.code << airport.name << '\n';
}

void displayDirectFlights() {
    string code;
    cout << "Enter airport code: ";
    cin >> code;
    int index = findAirportIndex(code);
    if (index == -1) {
        cout << "Airport code not found.\n";
        return;
    }
    cout << "\nDirect flights from " << airports[index].code << ":\n";
    for (const Flight& flight : graph[index])
        cout << "  " << left << setw(5) << airports[flight.destination].code
             << right << flight.distance << " miles\n";
}

void findShortestRoute() {
    string startCode, endCode;
    cout << "Starting airport: ";
    cin >> startCode;
    cout << "Destination: ";
    cin >> endCode;
    int start = findAirportIndex(startCode);
    int destination = findAirportIndex(endCode);
    if (start == -1 || destination == -1) {
        cout << "One or both airport codes are invalid.\n";
        return;
    }

    const double INF = numeric_limits<double>::infinity();
    vector<double> distance(airports.size(), INF);
    vector<int> parent(airports.size(), -1);
    priority_queue<QueueItem, vector<QueueItem>, CompareDistance> pq;
    distance[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        QueueItem current = pq.top();
        pq.pop();
        if (current.distance > distance[current.airport]) continue; // skip stale entry
        if (current.airport == destination) break;

        for (const Flight& flight : graph[current.airport]) {
            double newDistance = distance[current.airport] + flight.distance;
            if (newDistance < distance[flight.destination]) {
                distance[flight.destination] = newDistance;
                parent[flight.destination] = current.airport;
                pq.push({newDistance, flight.destination});
            }
        }
    }

    if (distance[destination] == INF) {
        cout << "No route exists between those airports.\n";
        return;
    }

    vector<int> route;
    for (int at = destination; at != -1; at = parent[at]) route.push_back(at);
    reverse(route.begin(), route.end());
    cout << "\nShortest route:\n";
    for (size_t i = 0; i < route.size(); i++) {
        cout << airports[route[i]].code;
        if (i + 1 < route.size()) cout << " -> ";
    }
    cout << "\nTotal distance: " << distance[destination] << " miles\n";
}

bool dfsReachable(int current, int destination, vector<bool>& visited) {
    if (current == destination) return true;
    visited[current] = true;
    for (const Flight& flight : graph[current]) {
        if (!visited[flight.destination] &&
            dfsReachable(flight.destination, destination, visited)) return true;
    }
    return false;
}

void checkRouteExists() {
    string startCode, endCode;
    cout << "Starting airport: ";
    cin >> startCode;
    cout << "Destination: ";
    cin >> endCode;
    int start = findAirportIndex(startCode);
    int destination = findAirportIndex(endCode);
    if (start == -1 || destination == -1) {
        cout << "One or both airport codes are invalid.\n";
        return;
    }
    vector<bool> visited(airports.size(), false);
    if (dfsReachable(start, destination, visited))
        cout << "A route exists between " << airports[start].code << " and "
             << airports[destination].code << ".\n";
    else
        cout << "No route exists between those airports.\n";
}

void dfsDisplay(int current, vector<bool>& visited) {
    visited[current] = true;
    cout << airports[current].code << " - " << airports[current].name << '\n';
    for (const Flight& flight : graph[current])
        if (!visited[flight.destination]) dfsDisplay(flight.destination, visited);
}

void displayReachable() {
    string code;
    cout << "Starting airport: ";
    cin >> code;
    int start = findAirportIndex(code);
    if (start == -1) {
        cout << "Airport code not found.\n";
        return;
    }
    vector<bool> visited(airports.size(), false);
    cout << "\nAirports reachable from " << airports[start].code << ":\n";
    dfsDisplay(start, visited);
}

void displayStatistics() {
    int totalConnections = 0;
    int highestDegree = -1;
    int busiestAirport = 0;
    double longest = -1;
    double shortest = numeric_limits<double>::infinity();

    for (int i = 0; i < static_cast<int>(graph.size()); i++) {
        int degree = static_cast<int>(graph[i].size());
        totalConnections += degree;
        if (degree > highestDegree) {
            highestDegree = degree;
            busiestAirport = i;
        }
        for (const Flight& flight : graph[i]) {
            longest = max(longest, flight.distance);
            shortest = min(shortest, flight.distance);
        }
    }
    totalConnections /= 2; // every two-way flight is stored twice
    double averageDegree = static_cast<double>(totalConnections * 2) / airports.size();

    cout << "\nNetwork Statistics\n";
    cout << "Total airports: " << airports.size() << '\n';
    cout << "Direct flight connections: " << totalConnections << '\n';
    cout << "Most connections: " << airports[busiestAirport].code
         << " (" << highestDegree << ")\n";
    cout << fixed << setprecision(2);
    cout << "Average connections per airport: " << averageDegree << '\n';
    cout << "Longest direct flight: " << longest << " miles\n";
    cout << "Shortest direct flight: " << shortest << " miles\n";
}

void displayMenu() {
    cout << "\nAIRLINE ROUTE PLANNER\n";
    cout << "---------------------\n";
    cout << "1. Display All Airports\n";
    cout << "2. Display Direct Flights from an Airport\n";
    cout << "3. Find Shortest Route\n";
    cout << "4. Check Whether a Route Exists\n";
    cout << "5. Display Reachable Airports\n";
    cout << "6. Display Network Statistics\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    buildGraph();
    int choice;
    do {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 7.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }
        switch (choice) {
            case 1: displayAirports(); break;
            case 2: displayDirectFlights(); break;
            case 3: findShortestRoute(); break;
            case 4: checkRouteExists(); break;
            case 5: displayReachable(); break;
            case 6: displayStatistics(); break;
            case 7: cout << "Exiting Airline Route Planner.\n"; break;
            default: cout << "Invalid choice. Please choose 1 through 7.\n";
        }
    } while (choice != 7);
    return 0;
}
