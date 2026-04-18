#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include "Flight.h"
#include "Graph.h"
#include "Radar.h"
#include "MinHeap.h"
#include "HashTable.h"
#include "AVL.h"
#include "IO.h"
#include "Utils.h"
#include "Config.h"

using namespace std;

void printHeader() {
    cout << "\n";
    cout << "  ************************************************************\n";
    cout << "  *                                                          *\n";
    cout << "  *              SKYNET AIR TRAFFIC CONTROL                  *\n";
    cout << "  *                   SIMULATOR v2.0                         *\n";
    cout << "  *                                                          *\n";
    cout << "  ************************************************************\n";
    cout << "\n";
}

void printSeparator() {
    cout << "  ------------------------------------------------------------\n";
}

void printSubHeader(const string& title) {
    cout << "\n  " << title << "\n";
    printSeparator();
}

void loadDemoData(Graph& graph, HashTable& hashTable, MinHeap& heap, AVL& avl) {
    cout << "\n  [*] Loading demo data...\n";

    int jfk = graph.addNode("JFK", 2, 3, true);
    int lhr = graph.addNode("LHR", 10, 5, true);
    int dxb = graph.addNode("DXB", 15, 12, true);
    int lax = graph.addNode("LAX", 5, 15, true);

    int n1 = graph.addNode("N1", 5, 4, false);
    int n2 = graph.addNode("N2", 8, 6, false);
    int n3 = graph.addNode("N3", 12, 9, false);
    int n4 = graph.addNode("N4", 7, 8, false);
    int n5 = graph.addNode("N5", 3, 10, false);

    graph.addEdge(jfk, n1, 4);
    graph.addEdge(n1, n2, 3);
    graph.addEdge(n2, lhr, 3);
    graph.addEdge(lhr, n3, 4);
    graph.addEdge(n3, dxb, 4);
    graph.addEdge(jfk, n4, 6);
    graph.addEdge(n4, n3, 5);
    graph.addEdge(n2, n4, 2);
    graph.addEdge(jfk, n5, 5);
    graph.addEdge(n5, lax, 6);
    graph.addEdge(n4, lax, 8);

    Flight* f1 = new Flight("PK-101", "Boeing-777", 85, PRIORITY_NORMAL, jfk);
    Flight* f2 = new Flight("UA-909", "Airbus-A380", 70, PRIORITY_HIGH, lhr);
    Flight* f3 = new Flight("EK-202", "Boeing-787", 60, PRIORITY_EMERGENCY, dxb);
    Flight* f4 = new Flight("BA-456", "Boeing-747", 45, PRIORITY_NORMAL, n1);

    f1->inAir = true; f1->crashed = false;
    f2->inAir = true; f2->crashed = false;
    f3->inAir = true; f3->crashed = false;
    f4->inAir = true; f4->crashed = false;

    hashTable.insert(f1);
    hashTable.insert(f2);
    hashTable.insert(f3);
    hashTable.insert(f4);

    heap.insert(f1);
    heap.insert(f2);
    heap.insert(f3);
    heap.insert(f4);

    graph.setOccupied(jfk, true);
    graph.setOccupied(lhr, true);
    graph.setOccupied(dxb, true);
    graph.setOccupied(n1, true);

    avl.insert(Utils::getCurrentTimestamp(), "PK-101", "DEPARTED", "Flight initialized at JFK");
    avl.insert(Utils::getCurrentTimestamp(), "UA-909", "DEPARTED", "Flight initialized at LHR");
    avl.insert(Utils::getCurrentTimestamp(), "EK-202", "DEPARTED", "Flight initialized at DXB");
    avl.insert(Utils::getCurrentTimestamp(), "BA-456", "DEPARTED", "Flight initialized at N1");

    cout << "  [+] Demo data loaded successfully!\n";
    cout << "  [+] 4 Airports created (JFK, LHR, DXB, LAX)\n";
    cout << "  [+] 5 Waypoints created (N1-N5)\n";
    cout << "  [+] 4 Active flights in airspace\n";
}

void showMainMenu() {
    printHeader();
    cout << "  [1] Airspace Visualizer\n";
    cout << "  [2] Airspace Configuration\n";
    cout << "  [3] Flight Control\n";
    cout << "  [4] Flight Lookup & Management\n";
    cout << "  [5] Route & Path Management\n";
    cout << "  [6] Flight History & Logs\n";
    cout << "  [7] System Management\n";
    cout << "  [0] Exit System\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showAirspaceMenu() {
    printSubHeader("AIRSPACE CONFIGURATION");
    cout << "  [1] Add Airport\n";
    cout << "  [2] Add Waypoint/Node\n";
    cout << "  [3] Add Flight Corridor (Edge)\n";
    cout << "  [4] View All Nodes\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showFlightControlMenu() {
    printSubHeader("FLIGHT CONTROL");
    cout << "  [1] Add Flight\n";
    cout << "  [2] Move Plane\n";
    cout << "  [3] Declare Emergency\n";
    cout << "  [4] Land Flight\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showLookupMenu() {
    printSubHeader("FLIGHT LOOKUP & MANAGEMENT");
    cout << "  [1] Search Flight by ID\n";
    cout << "  [2] Update Flight Info\n";
    cout << "  [3] View All Active Flights\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showRouteMenu() {
    printSubHeader("ROUTE & PATH MANAGEMENT");
    cout << "  [1] Find Safe Route\n";
    cout << "  [2] Assign Flight Path\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showHistoryMenu() {
    printSubHeader("FLIGHT HISTORY & LOGS");
    cout << "  [1] Print Full Log\n";
    cout << "  [2] Print Crashed Flights Only\n";
    cout << "  [3] Print Landed Flights Only\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void showSystemMenu() {
    printSubHeader("SYSTEM MANAGEMENT");
    cout << "  [1] Save State\n";
    cout << "  [2] Load State\n";
    cout << "  [3] Reset System\n";
    cout << "  [4] Load Demo Data\n";
    cout << "  [0] Back to Main Menu\n";
    printSeparator();
    cout << "  Enter your choice: ";
}

void airspaceVisualizer(Radar& radar, Graph& graph, HashTable& hashTable, MinHeap& heap) {
    printSubHeader("AIRSPACE RADAR VISUALIZATION");
    radar.clearGrid();
    radar.placeAirports(graph);
    radar.placePlanes(hashTable);
    radar.draw(hashTable);

    cout << "\n  LANDING QUEUE STATUS:\n";
    printSeparator();

    if (heap.isEmpty()) {
        cout << "  No flights in landing queue\n";
    }
    else {
        Flight* next = heap.peek();
        if (next) {
            cout << "  Next to land: " << next->id << " | Priority: " << next->priority
                << " | Fuel: " << next->fuel_percent << "%\n";
        }

        int queueSize = heap.getSize();
        if (queueSize > 1) {
            cout << "  Flights waiting: " << (queueSize - 1) << "\n";
        }
    }
    cout << "\n";
}

void addFlight(Graph& graph, HashTable& hashTable, MinHeap& heap, AVL& avl) {
    printSubHeader("ADD NEW FLIGHT");

    string id, model;
    int fuel, priority, nodeIndex;

    cout << "  Enter Flight ID: ";
    cin >> id;

    if (hashTable.search(id) != nullptr) {
        cout << "\n  [!] ERROR: Flight ID already exists!\n";
        return;
    }

    cout << "  Enter Aircraft Model: ";
    cin >> model;
    cout << "  Enter Fuel Percentage (0-100): ";
    cin >> fuel;

    if (fuel < 0 || fuel > 100) {
        cout << "\n  [!] ERROR: Invalid fuel percentage!\n";
        return;
    }

    cout << "\n  Priority Levels:\n";
    cout << "    [1] EMERGENCY (Medical/Engine Failure/Hijack)\n";
    cout << "    [2] HIGH (Low Fuel)\n";
    cout << "    [3] NORMAL (Commercial)\n";
    cout << "  Enter Priority (1-3): ";
    cin >> priority;

    if (priority < PRIORITY_EMERGENCY || priority > PRIORITY_NORMAL) {
        cout << "\n  [!] ERROR: Invalid priority level!\n";
        return;
    }

    cout << "\n  Available nodes:\n";
    printSeparator();
    int nodeCount = graph.getNodeCount();
    bool hasAvailable = false;

    for (int i = 0; i < nodeCount; i++) {
        Node* node = graph.getNode(i);
        if (node && !graph.isOccupied(i)) {
            cout << "    [" << i << "] " << node->id << " (" << node->x << "," << node->y << ")";
            if (node->isAirport) cout << " [AIRPORT]";
            cout << "\n";
            hasAvailable = true;
        }
    }

    if (!hasAvailable) {
        cout << "  [!] ERROR: No available nodes!\n";
        return;
    }

    cout << "\n  Enter Node Index: ";
    cin >> nodeIndex;

    if (nodeIndex < 0 || nodeIndex >= nodeCount || graph.isOccupied(nodeIndex)) {
        cout << "\n  [!] ERROR: Invalid or occupied node!\n";
        return;
    }

    Flight* flight = new Flight(id, model, fuel, priority, nodeIndex);
    hashTable.insert(flight);
    heap.insert(flight);
    graph.setOccupied(nodeIndex, true);

    avl.insert(Utils::getCurrentTimestamp(), id, "DEPARTED", "Flight added to system");

    cout << "\n  [+] Flight " << id << " added successfully!\n";
    cout << "  [+] Position: " << graph.getNode(nodeIndex)->id << "\n";
    cout << "  [+] Priority: " << priority << " | Fuel: " << fuel << "%\n";
}

void movePlane(HashTable& hashTable, MinHeap& heap, AVL& avl, Graph& graph) {
    printSubHeader("MOVE AIRCRAFT");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    if (!flight->inAir || flight->crashed) {
        cout << "\n  [!] ERROR: Flight is not in air!\n";
        return;
    }

    Node* currentNode = graph.getNode(flight->nodeIndex);
    cout << "\n  Current Position: " << currentNode->id << " (" << currentNode->x << "," << currentNode->y << ")\n";
    cout << "  Current Fuel: " << flight->fuel_percent << "%\n";

    cout << "\n  Available destinations:\n";
    printSeparator();
    int nodeCount = graph.getNodeCount();
    bool hasAvailable = false;

    for (int i = 0; i < nodeCount; i++) {
        Node* node = graph.getNode(i);
        if (node && !graph.isOccupied(i)) {
            cout << "    [" << i << "] " << node->id << " (" << node->x << "," << node->y << ")";
            if (node->isAirport) cout << " [AIRPORT]";
            cout << "\n";
            hasAvailable = true;
        }
    }

    if (!hasAvailable) {
        cout << "  [!] WARNING: All nodes occupied!\n";
        return;
    }

    int newNodeIndex;
    cout << "\n  Enter Target Node Index: ";
    cin >> newNodeIndex;

    if (newNodeIndex < 0 || newNodeIndex >= nodeCount) {
        cout << "\n  [!] ERROR: Invalid node index!\n";
        return;
    }

    if (graph.isOccupied(newNodeIndex) && !graph.getNode(newNodeIndex)->isAirport) {
        cout << "\n  [!] COLLISION AVOIDED: Target node is occupied!\n";
        return;
    }

    if (flight->fuel_percent < FUEL_COST_PER_MOVE) {
        cout << "\n  [!] ERROR: Insufficient fuel for movement!\n";
        return;
    }

    graph.setOccupied(flight->nodeIndex, false);
    flight->nodeIndex = newNodeIndex;
    flight->fuel_percent -= FUEL_COST_PER_MOVE;
    graph.setOccupied(newNodeIndex, true);

    if (flight->fuel_percent < LOW_FUEL_THRESHOLD && flight->priority > AUTO_PRIORITY_THRESHOLD) {
        heap.decreaseKey(flight->heapIndex, AUTO_PRIORITY_THRESHOLD);
        avl.insert(Utils::getCurrentTimestamp(), id, "EMERGENCY", "Low fuel - auto priority upgraded");
        cout << "\n  [!] AUTO-EMERGENCY: Priority upgraded due to low fuel!\n";
    }

    Node* node = graph.getNode(newNodeIndex);
    avl.insert(Utils::getCurrentTimestamp(), id, "MOVED", "Flight moved to " + node->id);

    cout << "\n  [+] Flight " << id << " moved to " << node->id << "\n";
    cout << "  [+] Remaining Fuel: " << flight->fuel_percent << "%\n";
}

void declareEmergency(HashTable& hashTable, MinHeap& heap, AVL& avl) {
    printSubHeader("DECLARE EMERGENCY");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    if (!flight->inAir || flight->crashed) {
        cout << "\n  [!] ERROR: Flight is not in air!\n";
        return;
    }

    int oldPriority = flight->priority;
    heap.decreaseKey(flight->heapIndex, PRIORITY_EMERGENCY);
    avl.insert(Utils::getCurrentTimestamp(), id, "EMERGENCY", "Emergency declared by pilot");

    cout << "\n  [!] EMERGENCY DECLARED for " << id << "!\n";
    cout << "  [+] Priority: " << oldPriority << " -> " << PRIORITY_EMERGENCY << "\n";
    cout << "  [+] Flight moved to top of landing queue\n";
}

void landFlight(HashTable& hashTable, MinHeap& heap, AVL& avl, Graph& graph) {
    printSubHeader("LAND AIRCRAFT");

    if (heap.isEmpty()) {
        cout << "  [!] No flights in landing queue!\n";
        return;
    }

    Flight* flight = heap.peek();
    Node* node = graph.getNode(flight->nodeIndex);

    if (!node || !node->isAirport) {
        cout << "  [!] ERROR: Flight " << flight->id << " is not at an airport!\n";
        cout << "  Current position: " << (node ? node->id : "Unknown") << "\n";
        return;
    }

    flight = heap.extractMin();
    flight->inAir = false;
    flight->timestamp_landed = Utils::getCurrentTimestamp();
    graph.setOccupied(flight->nodeIndex, false);

    avl.insert(Utils::getCurrentTimestamp(), flight->id, "LANDED", "Flight landed at " + node->id);

    cout << "\n  [+] LANDING SUCCESSFUL!\n";
    cout << "  [+] Flight: " << flight->id << "\n";
    cout << "  [+] Airport: " << node->id << "\n";
    cout << "  [+] Final Fuel: " << flight->fuel_percent << "%\n";
}

void searchFlight(HashTable& hashTable, Graph& graph) {
    printSubHeader("FLIGHT INFORMATION");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    Node* node = graph.getNode(flight->nodeIndex);

    cout << "\n";
    printSeparator();
    cout << "  Flight ID       : " << flight->id << "\n";
    cout << "  Aircraft Model  : " << flight->model << "\n";
    cout << "  Fuel Level      : " << flight->fuel_percent << "%\n";
    cout << "  Priority        : " << flight->priority;
    if (flight->priority == 1) cout << " (EMERGENCY)";
    else if (flight->priority == 2) cout << " (HIGH)";
    else cout << " (NORMAL)";
    cout << "\n";
    cout << "  Position        : " << (node ? node->id : "Unknown") << "\n";
    cout << "  Status          : ";
    if (flight->crashed) cout << "CRASHED";
    else if (flight->inAir) cout << "IN AIR";
    else cout << "LANDED";
    cout << "\n";
    printSeparator();
}

void viewAllFlights(HashTable& hashTable, Graph& graph) {
    printSubHeader("ALL ACTIVE FLIGHTS");

    int flightArraySize = INITIAL_FLIGHT_ARRAY_SIZE;
    Flight** flights = new Flight * [flightArraySize];
    int count = 0;
    hashTable.getAllFlights(flights, count, flightArraySize);

    if (count >= flightArraySize) {
        delete[] flights;
        flights = new Flight * [count + 100];
        count = 0;
        hashTable.getAllFlights(flights, count);
    }

    if (count == 0) {
        cout << "  No flights in system\n";
        delete[] flights;
        return;
    }

    cout << "\n";
    cout << "  " << setw(12) << "Flight ID"
        << setw(15) << "Model"
        << setw(8) << "Fuel%"
        << setw(10) << "Priority"
        << setw(12) << "Position"
        << setw(10) << "Status" << "\n";
    printSeparator();

    for (int i = 0; i < count; i++) {
        Flight* f = flights[i];
        Node* node = graph.getNode(f->nodeIndex);

        cout << "  " << setw(12) << f->id
            << setw(15) << f->model
            << setw(8) << f->fuel_percent
            << setw(10) << f->priority
            << setw(12) << (node ? node->id : "???")
            << setw(10);

        if (f->crashed) cout << "CRASHED";
        else if (f->inAir) cout << "AIRBORNE";
        else cout << "LANDED";
        cout << "\n";
    }

    cout << "\n  Total Flights: " << count << "\n";
    delete[] flights;
}

void updateFlightInfo(HashTable& hashTable, MinHeap& heap, AVL& avl) {
    printSubHeader("UPDATE FLIGHT INFORMATION");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    cout << "\n  Current Information:\n";
    cout << "    Model    : " << flight->model << "\n";
    cout << "    Fuel     : " << flight->fuel_percent << "%\n";
    cout << "    Priority : " << flight->priority << "\n";

    cout << "\n  What to update?\n";
    cout << "    [1] Fuel Level\n";
    cout << "    [2] Priority\n";
    cout << "    [3] Both\n";
    cout << "  Choice: ";

    int choice;
    cin >> choice;

    if (choice == 1 || choice == 3) {
        int newFuel;
        cout << "\n  Enter new Fuel % (0-100): ";
        cin >> newFuel;
        if (newFuel >= 0 && newFuel <= 100) {
            flight->fuel_percent = newFuel;
            avl.insert(Utils::getCurrentTimestamp(), id, "UPDATED", "Fuel updated to " + to_string(newFuel) + "%");
            cout << "  [+] Fuel updated\n";
        }
        else {
            cout << "  [!] Invalid fuel value\n";
        }
    }

    if (choice == 2 || choice == 3) {
        int newPriority;
        cout << "\n  Enter new Priority (1-3): ";
        cin >> newPriority;
        if (newPriority >= PRIORITY_EMERGENCY && newPriority <= PRIORITY_NORMAL) {
            int oldPriority = flight->priority;
            flight->priority = newPriority;
            if (newPriority < oldPriority) {
                heap.decreaseKey(flight->heapIndex, newPriority);
            }
            avl.insert(Utils::getCurrentTimestamp(), id, "UPDATED", "Priority updated to " + to_string(newPriority));
            cout << "  [+] Priority updated\n";
        }
        else {
            cout << "  [!] Invalid priority value\n";
        }
    }
}

void findSafeRoute(Graph& graph, HashTable& hashTable) {
    printSubHeader("FIND SAFE ROUTE");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    PathNode* path = graph.findNearestAirportDijkstra(flight->nodeIndex, true);

    if (!path) {
        cout << "\n  [!] No safe route to airport found!\n";
        return;
    }

    cout << "\n  SAFE ROUTE TO NEAREST AIRPORT:\n";
    printSeparator();

    PathNode* curr = path;
    int step = 1;
    while (curr) {
        Node* node = graph.getNode(curr->nodeIndex);
        if (node) {
            cout << "  Step " << step << ": " << node->id << " (" << node->x << "," << node->y << ")";
            if (node->isAirport) cout << " [DESTINATION AIRPORT]";
            cout << "\n";
            step++;
        }
        curr = curr->next;
    }

    graph.clearPath(path);
}

void assignFlightPath(Graph& graph, HashTable& hashTable, AVL& avl) {
    printSubHeader("ASSIGN FLIGHT PATH");

    string id;
    cout << "  Enter Flight ID: ";
    cin >> id;

    Flight* flight = hashTable.search(id);
    if (!flight) {
        cout << "\n  [!] ERROR: Flight not found!\n";
        return;
    }

    if (!flight->inAir || flight->crashed) {
        cout << "\n  [!] ERROR: Flight is not in air!\n";
        return;
    }

    PathNode* path = graph.findNearestAirportDijkstra(flight->nodeIndex, true);

    if (!path) {
        cout << "\n  [!] No safe route to airport found!\n";
        return;
    }

    cout << "\n  ASSIGNED FLIGHT PATH:\n";
    printSeparator();

    PathNode* curr = path;
    int step = 1;
    while (curr) {
        Node* node = graph.getNode(curr->nodeIndex);
        if (node) {
            cout << "  Step " << step << ": " << node->id << " (" << node->x << "," << node->y << ")";
            if (node->isAirport) cout << " [TARGET AIRPORT]";
            cout << "\n";
            step++;
        }
        curr = curr->next;
    }

    avl.insert(Utils::getCurrentTimestamp(), id, "PATH_ASSIGNED", "Flight path assigned to nearest airport");
    cout << "\n  [+] Path assignment recorded in flight log\n";

    graph.clearPath(path);
}

void printCrashedFlights(AVL& avl) {
    printSubHeader("CRASHED FLIGHTS LOG");

    int logArraySize = INITIAL_LOG_ARRAY_SIZE;
    LogEntry* logs = new LogEntry[logArraySize];
    int count = 0;
    avl.collectLogs(logs, count, logArraySize);

    if (count >= logArraySize) {
        delete[] logs;
        logArraySize = count * 2;
        logs = new LogEntry[logArraySize];
        avl.collectLogs(logs, count, logArraySize);
    }

    cout << "\n  " << setw(15) << "Timestamp"
        << setw(15) << "Flight ID"
        << setw(20) << "Status"
        << setw(30) << "Notes" << "\n";
    printSeparator();

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (logs[i].status == "CRASHED") {
            cout << "  " << setw(15) << logs[i].timestamp
                << setw(15) << logs[i].flightId
                << setw(20) << logs[i].status
                << setw(30) << logs[i].notes << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "  No crashed flights found.\n";
    }
    cout << "\n";
    delete[] logs;
}

void printLandedFlights(AVL& avl) {
    printSubHeader("LANDED FLIGHTS LOG");

    int logArraySize = INITIAL_LOG_ARRAY_SIZE;
    LogEntry* logs = new LogEntry[logArraySize];
    int count = 0;
    avl.collectLogs(logs, count, logArraySize);

    if (count >= logArraySize) {
        delete[] logs;
        logArraySize = count * 2;
        logs = new LogEntry[logArraySize];
        avl.collectLogs(logs, count, logArraySize);
    }

    cout << "\n  " << setw(15) << "Timestamp"
        << setw(15) << "Flight ID"
        << setw(20) << "Status"
        << setw(30) << "Notes" << "\n";
    printSeparator();

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (logs[i].status == "LANDED") {
            cout << "  " << setw(15) << logs[i].timestamp
                << setw(15) << logs[i].flightId
                << setw(20) << logs[i].status
                << setw(30) << logs[i].notes << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "  No landed flights found.\n";
    }
    cout << "\n";
    delete[] logs;
}

void resetSystem(Graph& graph, HashTable& hashTable, MinHeap& heap, AVL& avl) {
    printSubHeader("RESET SYSTEM");

    cout << "  [!] WARNING: This will delete all flights and logs!\n";
    cout << "  Are you sure? (Y/N): ";

    char confirm;
    cin >> confirm;

    if (confirm != 'Y' && confirm != 'y') {
        cout << "\n  [*] Reset cancelled\n";
        return;
    }

    int flightArraySize = INITIAL_FLIGHT_ARRAY_SIZE;
    Flight** flights = new Flight * [flightArraySize];
    int count = 0;
    hashTable.getAllFlights(flights, count, flightArraySize);

    if (count >= flightArraySize) {
        delete[] flights;
        flights = new Flight * [count + 100];
        count = 0;
        hashTable.getAllFlights(flights, count);
    }

    for (int i = 0; i < count; i++) {
        if (flights[i]) {
            string id = flights[i]->id;
            hashTable.remove(id);
            delete flights[i];
        }
    }
    delete[] flights;

    while (!heap.isEmpty()) {
        heap.extractMin();
    }

    avl.clear();

    int nodeCount = graph.getNodeCount();
    for (int i = 0; i < nodeCount; i++) {
        graph.setOccupied(i, false);
    }

    cout << "\n  [+] System reset successfully!\n";
    cout << "  [+] All flights removed\n";
    cout << "  [+] All logs cleared\n";
    cout << "  [*] Use System Management > Load Demo Data to get started\n";
}

void addAirport(Graph& graph) {
    printSubHeader("ADD AIRPORT");

    string id;
    int x, y;

    cout << "  Enter Airport ID (e.g., JFK): ";
    cin >> id;

    if (graph.findNodeIndex(id) != -1) {
        cout << "\n  [!] ERROR: Node with ID \"" << id << "\" already exists!\n";
        return;
    }

    cout << "  Enter X coordinate (0-" << (GRID_COLS - 1) << "): ";
    cin >> x;
    cout << "  Enter Y coordinate (0-" << (GRID_ROWS - 1) << "): ";
    cin >> y;

    if (x < 0 || x >= GRID_COLS || y < 0 || y >= GRID_ROWS) {
        cout << "\n  [!] ERROR: Coordinates out of grid bounds!\n";
        return;
    }

    int nodeIndex = graph.addNode(id, x, y, true);
    cout << "\n  [+] Airport \"" << id << "\" added at (" << x << "," << y << ")\n";
    cout << "  [+] Node Index: " << nodeIndex << "\n";
}

void addWaypoint(Graph& graph) {
    printSubHeader("ADD WAYPOINT");

    string id;
    int x, y;

    cout << "  Enter Waypoint ID (e.g., N1): ";
    cin >> id;

    if (graph.findNodeIndex(id) != -1) {
        cout << "\n  [!] ERROR: Node with ID \"" << id << "\" already exists!\n";
        return;
    }

    cout << "  Enter X coordinate (0-" << (GRID_COLS - 1) << "): ";
    cin >> x;
    cout << "  Enter Y coordinate (0-" << (GRID_ROWS - 1) << "): ";
    cin >> y;

    if (x < 0 || x >= GRID_COLS || y < 0 || y >= GRID_ROWS) {
        cout << "\n  [!] ERROR: Coordinates out of grid bounds!\n";
        return;
    }

    int nodeIndex = graph.addNode(id, x, y, false);
    cout << "\n  [+] Waypoint \"" << id << "\" added at (" << x << "," << y << ")\n";
    cout << "  [+] Node Index: " << nodeIndex << "\n";
}

void addFlightCorridor(Graph& graph) {
    printSubHeader("ADD FLIGHT CORRIDOR");

    string fromId, toId;
    int weight;

    cout << "  Enter source node ID: ";
    cin >> fromId;
    cout << "  Enter destination node ID: ";
    cin >> toId;
    cout << "  Enter edge weight (distance/cost): ";
    cin >> weight;

    if (weight < 0) {
        cout << "\n  [!] ERROR: Weight must be non-negative!\n";
        return;
    }

    int fromIndex = graph.findNodeIndex(fromId);
    int toIndex = graph.findNodeIndex(toId);

    if (fromIndex == -1) {
        cout << "\n  [!] ERROR: Source node \"" << fromId << "\" not found!\n";
        return;
    }

    if (toIndex == -1) {
        cout << "\n  [!] ERROR: Destination node \"" << toId << "\" not found!\n";
        return;
    }

    if (fromIndex == toIndex) {
        cout << "\n  [!] ERROR: Source and destination cannot be the same!\n";
        return;
    }

    graph.addEdge(fromIndex, toIndex, weight);
    cout << "\n  [+] Flight corridor added from \"" << fromId << "\" to \"" << toId << "\"\n";
    cout << "  [+] Weight: " << weight << "\n";
}

void viewAllNodes(Graph& graph) {
    printSubHeader("ALL NODES IN AIRSPACE");

    int nodeCount = graph.getNodeCount();

    if (nodeCount == 0) {
        cout << "  No nodes in the system.\n";
        return;
    }

    cout << "\n  " << setw(8) << "Index"
        << setw(12) << "ID"
        << setw(8) << "X"
        << setw(8) << "Y"
        << setw(12) << "Type"
        << setw(12) << "Occupied" << "\n";
    printSeparator();

    for (int i = 0; i < nodeCount; i++) {
        Node* node = graph.getNode(i);
        if (node) {
            cout << "  " << setw(8) << i
                << setw(12) << node->id
                << setw(8) << node->x
                << setw(8) << node->y
                << setw(12) << (node->isAirport ? "Airport" : "Waypoint")
                << setw(12) << (graph.isOccupied(i) ? "Yes" : "No") << "\n";
        }
    }
    cout << "\n  Total Nodes: " << nodeCount << "\n";
}

void simulateStep(HashTable& hashTable, MinHeap& heap, AVL& avl, Graph& graph) {
    int flightArraySize = INITIAL_FLIGHT_ARRAY_SIZE;
    Flight** flights = new Flight * [flightArraySize];
    int count = 0;
    hashTable.getAllFlights(flights, count, flightArraySize);

    if (count >= flightArraySize) {
        delete[] flights;
        flights = new Flight * [count + 100];
        count = 0;
        hashTable.getAllFlights(flights, count);
    }

    for (int i = 0; i < count; i++) {
        Flight* flight = flights[i];
        if (flight && flight->inAir && !flight->crashed) {
            Utils::updateFuelAndCheckEmergency(flight, heap, avl, graph, hashTable);
            if (flight->inAir && !flight->crashed) {
                Utils::moveFlightTowardsAirport(flight, graph, hashTable, avl);
            }
        }
    }
    delete[] flights;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Graph graph;
    HashTable hashTable;
    MinHeap heap;
    AVL avl;
    Radar radar;

    radar.setGraph(&graph);

    cout << "\n  Initializing SkyNet Air Traffic Control System...\n";
    cout << "  System initialized successfully!\n";
    cout << "  Use System Management > Load Demo Data to get started.\n";
    cout << "\n  Press Enter to continue...";
    cin.get();

    int choice;
    do {
        system("cls");
        showMainMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            system("cls");
            airspaceVisualizer(radar, graph, hashTable, heap);
            cout << "\n  Press Enter to continue...";
            cin.ignore();
            cin.get();
            break;

        case 2: {
            int subChoice;
            do {
                system("cls");
                showAirspaceMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: addAirport(graph); break;
                case 2: addWaypoint(graph); break;
                case 3: addFlightCorridor(graph); break;
                case 4: viewAllNodes(graph); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 3: {
            int subChoice;
            do {
                system("cls");
                showFlightControlMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: addFlight(graph, hashTable, heap, avl); break;
                case 2: movePlane(hashTable, heap, avl, graph); break;
                case 3: declareEmergency(hashTable, heap, avl); break;
                case 4: landFlight(hashTable, heap, avl, graph); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 4: {
            int subChoice;
            do {
                system("cls");
                showLookupMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: searchFlight(hashTable, graph); break;
                case 2: updateFlightInfo(hashTable, heap, avl); break;
                case 3: viewAllFlights(hashTable, graph); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 5: {
            int subChoice;
            do {
                system("cls");
                showRouteMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: findSafeRoute(graph, hashTable); break;
                case 2: assignFlightPath(graph, hashTable, avl); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 6: {
            int subChoice;
            do {
                system("cls");
                showHistoryMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: {
                    printSubHeader("COMPLETE FLIGHT LOG");
                    avl.inOrderPrint();
                    break;
                }
                case 2: printCrashedFlights(avl); break;
                case 3: printLandedFlights(avl); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 7: {
            int subChoice;
            do {
                system("cls");
                showSystemMenu();
                cin >> subChoice;

                system("cls");
                switch (subChoice) {
                case 1: {
                    printSubHeader("SAVE SYSTEM STATE");
                    IO::saveState(hashTable, avl);
                    break;
                }
                case 2: {
                    printSubHeader("LOAD SYSTEM STATE");
                    IO::loadState(hashTable, heap, avl, graph, radar);
                    break;
                }
                case 3: resetSystem(graph, hashTable, heap, avl); break;
                case 4: loadDemoData(graph, hashTable, heap, avl); break;
                case 0: break;
                default: cout << "\n  [!] Invalid choice!\n";
                }

                if (subChoice != 0) {
                    cout << "\n  Press Enter to continue...";
                    cin.ignore();
                    cin.get();
                }
            } while (subChoice != 0);
            break;
        }

        case 0:
            cout << "\n  Shutting down SkyNet ATC System...\n";
            cout << "  Thank you for using SkyNet!\n\n";
            break;

        default:
            cout << "\n  [!] Invalid choice! Please try again.\n";
            cout << "\n  Press Enter to continue...";
            cin.ignore();
            cin.get();
        }

        if (choice != 0) {
            simulateStep(hashTable, heap, avl, graph);
        }

    } while (choice != 0);

    int flightArraySize = INITIAL_FLIGHT_ARRAY_SIZE;
    Flight** flights = new Flight * [flightArraySize];
    int count = 0;
    hashTable.getAllFlights(flights, count, flightArraySize);

    if (count >= flightArraySize) {
        delete[] flights;
        flights = new Flight * [count + 100];
        count = 0;
        hashTable.getAllFlights(flights, count);
    }

    for (int i = 0; i < count; i++) {
        delete flights[i];
    }
    delete[] flights;

    return 0;
}