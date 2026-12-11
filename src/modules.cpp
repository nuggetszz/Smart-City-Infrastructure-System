#include <iostream>
#include <iomanip>
#include "modules.h"

using namespace std;

// Input validation helper to prevent infinite loops on wrong input
int getValidInt(string prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Invalid input! Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void loadInitialData(
    Road roads[], int &roadCount,
    Facility facilities[], int &facilityCount,
    EmergencyUnit units[], int &unitCount,
    Utility utilities[], int &utilityCount,
    Request requests[], int &requestCount
) {
    // Sample Roads
    roads[0] = {103, "Espana Blvd", "District A", 9, "Good"};
    roads[1] = {101, "Lacson Ave", "District B", 6, "Under Repair"};
    roads[2] = {105, "Dapitan St", "District C", 4, "Good"};
    roads[3] = {102, "P. Noval St", "District A", 8, "Good"};
    roads[4] = {104, "Quezon Ave", "District D", 7, "Closed"};
    roadCount = 5;

    // Sample Facilities
    facilities[0] = {201, "City General Hospital", "Hospital", "District A", 500, "Open"};
    facilities[1] = {202, "Central High School", "School", "District B", 1200, "Open"};
    facilities[2] = {203, "Rizal Memorial Park", "Park", "District C", 800, "Full"};
    facilityCount = 3;

    // Sample Emergency Units
    units[0] = {301, "Ambulance", "District A", "Available", "Standby"};
    units[1] = {302, "Fire Truck", "District B", "Dispatched", "En Route"};
    units[2] = {303, "Police Patrol", "District C", "Available", "Patrolling"};
    unitCount = 3;

    // Sample Utilities
    utilities[0] = {401, "Water", "District A", "Normal", 68};
    utilities[1] = {402, "Electricity", "District B", "Warning", 91};
    utilities[2] = {403, "Waste", "District C", "Normal", 55};
    utilityCount = 3;

    // Sample Citizen Requests
    requests[0] = {501, "Juan Dela Cruz", "Pothole Repair", "District A", "High", "Pending"};
    requests[1] = {502, "Maria Santos", "Streetlight Outage", "District B", "Medium", "In Progress"};
    requests[2] = {503, "Pedro Reyes", "Water Leak", "District C", "High", "Resolved"};
    requestCount = 3;
}

// =========================================================
// MODULE 1: ROAD & TRANSPORTATION MANAGEMENT
// =========================================================
void viewRoads(Road roads[], int roadCount) {
    cout << "\n--- ROAD RECORDS ---\n";
    cout << left << setw(8) << "ID" << setw(18) << "Name"
         << setw(14) << "Location" << setw(10) << "Traffic" << "Condition\n";
    cout << "-----------------------------------------------------------------\n";
    for (int i = 0; i < roadCount; i++) {
        cout << left << setw(8) << roads[i].id
             << setw(18) << roads[i].name
             << setw(14) << roads[i].location
             << setw(10) << roads[i].trafficLevel
             << roads[i].condition << "\n";
    }
}

void displayRoadMatrix() {
    // Required 6: 2D Matrix representing District Road Connectivity
    const int SIZE = 4;
    char districts[SIZE] = {'A', 'B', 'C', 'D'};
    int connectivity[SIZE][SIZE] = {
        {0, 1, 1, 0},
        {1, 0, 1, 1},
        {1, 1, 0, 1},
        {0, 1, 1, 0}
    };

    cout << "\n--- DISTRICT ROAD CONNECTIVITY MATRIX (1 = Connected, 0 = None) ---\n";
    cout << "    A  B  C  D\n";
    for (int i = 0; i < SIZE; i++) {
        cout << " " << districts[i] << "  ";
        int rowConnections = 0;
        for (int j = 0; j < SIZE; j++) {
            cout << connectivity[i][j] << "  ";
            rowConnections += connectivity[i][j];
        }
        cout << "| Total Links: " << rowConnections << "\n";
    }
}

void simulateDynamicTraffic() {
    // Required 3: Dynamic Memory Allocation (new[] and delete[])
    int size = getValidInt("\nEnter number of road sensors to allocate dynamically (1-20): ", 1, 20);

    int *trafficData = new int[size]; // Dynamic allocation on the heap
    int sum = 0;

    for (int i = 0; i < size; i++) {
        trafficData[i] = getValidInt("Enter sensor #" + to_string(i + 1) + " traffic reading (1-10): ", 1, 10);
        sum += trafficData[i];
    }

    cout << "\n[Dynamic Sensor Report]\n";
    cout << "Memory Address of dynamic array: " << trafficData << "\n";
    cout << "Average Sensor Traffic Level: " << (double)sum / size << "\n";

    // Freeing dynamically allocated memory to prevent memory leaks
    delete[] trafficData;
    trafficData = nullptr;
    cout << "Dynamic memory properly freed using delete[] and set to nullptr.\n";
}

void roadMenu(Road roads[], int &roadCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   ROAD & TRANSPORTATION MANAGEMENT\n";
        cout << "=========================================\n";
        cout << "[1] View All Roads (Traversal)\n";
        cout << "[2] Add Road (Insertion)\n";
        cout << "[3] Update Road\n";
        cout << "[4] Delete Road\n";
        cout << "[5] View District Connectivity Matrix\n";
        cout << "[6] Dynamic Traffic Sensor Simulation\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 6);

        if (choice == 1) {
            viewRoads(roads, roadCount);
        } else if (choice == 2) {
            if (roadCount >= MAX_RECORDS) {
                cout << "Array is full!\n";
            } else {
                Road r;
                r.id = getValidInt("Enter Road ID (100-999): ", 100, 999);
                cout << "Enter Road Name: ";
                getline(cin, r.name);
                cout << "Enter Location: ";
                getline(cin, r.location);
                r.trafficLevel = getValidInt("Enter Traffic Level (1-10): ", 1, 10);
                cout << "Enter Condition (Good/Under Repair/Closed): ";
                getline(cin, r.condition);

                roads[roadCount] = r;
                roadCount++;
                cout << "Road added successfully!\n";
            }
        } else if (choice == 3) {
            int id = getValidInt("Enter Road ID to update: ", 100, 999);
            int idx = linearSearchRoadByID(roads, roadCount, id);
            if (idx == -1) {
                cout << "Road ID not found.\n";
            } else {
                roads[idx].trafficLevel = getValidInt("Enter new Traffic Level (1-10): ", 1, 10);
                cout << "Enter new Condition: ";
                getline(cin, roads[idx].condition);
                cout << "Road updated!\n";
            }
        } else if (choice == 4) {
            int id = getValidInt("Enter Road ID to delete: ", 100, 999);
            int idx = linearSearchRoadByID(roads, roadCount, id);
            if (idx == -1) {
                cout << "Road ID not found.\n";
            } else {
                // Shift elements left to close the gap
                for (int i = idx; i < roadCount - 1; i++) {
                    roads[i] = roads[i + 1];
                }
                roadCount--;
                cout << "Road deleted!\n";
            }
        } else if (choice == 5) {
            displayRoadMatrix();
        } else if (choice == 6) {
            simulateDynamicTraffic();
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 2: PUBLIC FACILITY MANAGEMENT
// =========================================================
void facilityMenu(Facility facilities[], int &facilityCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   PUBLIC FACILITY MANAGEMENT\n";
        cout << "=========================================\n";
        cout << "[1] View Facilities\n";
        cout << "[2] Add Facility\n";
        cout << "[3] Update Facility Status\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 3);

        if (choice == 1) {
            cout << "\n--- PUBLIC FACILITIES ---\n";
            for (int i = 0; i < facilityCount; i++) {
                cout << "ID: " << facilities[i].id << " | " << facilities[i].name
                     << " (" << facilities[i].type << ") | Loc: " << facilities[i].location
                     << " | Cap: " << facilities[i].capacity << " | Status: " << facilities[i].status << "\n";
            }
        } else if (choice == 2 && facilityCount < MAX_RECORDS) {
            Facility f;
            f.id = getValidInt("Enter Facility ID (200-999): ", 200, 999);
            cout << "Enter Facility Name: "; getline(cin, f.name);
            cout << "Enter Type (School/Hospital/Park): "; getline(cin, f.type);
            cout << "Enter Location: "; getline(cin, f.location);
            f.capacity = getValidInt("Enter Capacity: ", 1, 50000);
            cout << "Enter Status (Open/Full/Closed): "; getline(cin, f.status);
            facilities[facilityCount++] = f;
            cout << "Facility added!\n";
        } else if (choice == 3) {
            int id = getValidInt("Enter Facility ID to update: ", 200, 999);
            bool found = false;
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i].id == id) {
                    cout << "Enter new Status (Open/Full/Closed): ";
                    getline(cin, facilities[i].status);
                    cout << "Status updated!\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Facility ID not found.\n";
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 3: EMERGENCY SERVICE MANAGEMENT (WITH POINTERS)
// =========================================================
void emergencyMenu(EmergencyUnit units[], int &unitCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   EMERGENCY SERVICE MANAGEMENT\n";
        cout << "=========================================\n";
        cout << "[1] View Emergency Units\n";
        cout << "[2] Add Emergency Unit\n";
        cout << "[3] Dispatch / Update Unit (Pointer Demo)\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 3);

        if (choice == 1) {
            cout << "\n--- EMERGENCY UNITS ---\n";
            for (int i = 0; i < unitCount; i++) {
                cout << "ID: " << units[i].id << " | " << units[i].unitType
                     << " | Loc: " << units[i].location
                     << " | Avail: " << units[i].availability
                     << " | Status: " << units[i].responseStatus << "\n";
            }
        } else if (choice == 2 && unitCount < MAX_RECORDS) {
            EmergencyUnit u;
            u.id = getValidInt("Enter Unit ID (300-999): ", 300, 999);
            cout << "Enter Unit Type (Ambulance/Fire Truck/Police): "; getline(cin, u.unitType);
            cout << "Enter Location: "; getline(cin, u.location);
            u.availability = "Available";
            u.responseStatus = "Standby";
            units[unitCount++] = u;
            cout << "Emergency unit added!\n";
        } else if (choice == 3) {
            // Required 2: Basic Pointer Usage (Address & Dereferencing)
            int id = getValidInt("Enter Unit ID to dispatch/update: ", 300, 999);
            EmergencyUnit *unitPtr = nullptr;

            for (int i = 0; i < unitCount; i++) {
                if (units[i].id == id) {
                    unitPtr = &units[i]; // Store memory address of the selected struct
                    break;
                }
            }

            if (unitPtr == nullptr) {
                cout << "Unit ID not found.\n";
            } else {
                cout << "[Pointer Info] Modifying record at memory address: " << unitPtr << "\n";
                cout << "Enter new Availability (Available/Dispatched): ";
                getline(cin, unitPtr->availability); // Dereferencing pointer via ->
                cout << "Enter new Response Status: ";
                getline(cin, (*unitPtr).responseStatus); // Explicit dereferencing
                cout << "Unit updated via pointer!\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 4: UTILITY MONITORING
// =========================================================
void utilityMenu(Utility utilities[], int &utilityCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   UTILITY MONITORING\n";
        cout << "=========================================\n";
        cout << "[1] View Utilities\n";
        cout << "[2] Add Utility Sensor\n";
        cout << "[3] Update Usage Level\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 3);

        if (choice == 1) {
            cout << "\n--- CITY UTILITIES ---\n";
            for (int i = 0; i < utilityCount; i++) {
                cout << "ID: " << utilities[i].id << " | " << utilities[i].type
                     << " | Area: " << utilities[i].area
                     << " | Status: " << utilities[i].status
                     << " | Usage: " << utilities[i].usageLevel << "%\n";
            }
        } else if (choice == 2 && utilityCount < MAX_RECORDS) {
            Utility ut;
            ut.id = getValidInt("Enter Utility ID (400-999): ", 400, 999);
            cout << "Enter Type (Water/Electricity/Waste): "; getline(cin, ut.type);
            cout << "Enter Area: "; getline(cin, ut.area);
            ut.usageLevel = getValidInt("Enter Usage Level (0-100%): ", 0, 100);
            ut.status = (ut.usageLevel > 85) ? "Warning" : "Normal";
            utilities[utilityCount++] = ut;
            cout << "Utility added!\n";
        } else if (choice == 3) {
            int id = getValidInt("Enter Utility ID: ", 400, 999);
            for (int i = 0; i < utilityCount; i++) {
                if (utilities[i].id == id) {
                    utilities[i].usageLevel = getValidInt("New Usage Level (0-100): ", 0, 100);
                    utilities[i].status = (utilities[i].usageLevel > 85) ? "Warning" : "Normal";
                    cout << "Utility updated!\n";
                    break;
                }
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 5: CITIZEN SERVICE REQUESTS
// =========================================================
void requestMenu(Request requests[], int &requestCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   CITIZEN SERVICE REQUESTS\n";
        cout << "=========================================\n";
        cout << "[1] View All Requests\n";
        cout << "[2] Submit New Request\n";
        cout << "[3] Update Request Status\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 3);

        if (choice == 1) {
            cout << "\n--- CITIZEN REQUESTS ---\n";
            for (int i = 0; i < requestCount; i++) {
                cout << "ID: " << requests[i].id << " | Citizen: " << requests[i].citizenName
                     << " | Issue: " << requests[i].category << " (" << requests[i].location << ")"
                     << " | Priority: " << requests[i].priority
                     << " | Status: " << requests[i].status << "\n";
            }
        } else if (choice == 2 && requestCount < MAX_RECORDS) {
            Request req;
            req.id = getValidInt("Enter Request ID (500-999): ", 500, 999);
            cout << "Citizen Name: "; getline(cin, req.citizenName);
            cout << "Category: "; getline(cin, req.category);
            cout << "Location: "; getline(cin, req.location);
            cout << "Priority (Low/Medium/High): "; getline(cin, req.priority);
            req.status = "Pending";
            requests[requestCount++] = req;
            cout << "Request submitted!\n";
        } else if (choice == 3) {
            int id = getValidInt("Enter Request ID: ", 500, 999);
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].id == id) {
                    cout << "Enter Status (Pending/In Progress/Resolved): ";
                    getline(cin, requests[i].status);
                    cout << "Request status updated!\n";
                    break;
                }
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 6: CITY STATISTICS
// =========================================================
void showCityStatistics(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Request requests[], int requestCount
) {
    int highTraffic = 0;
    for (int i = 0; i < roadCount; i++) {
        if (roads[i].trafficLevel >= 7) highTraffic++;
    }

    int pendingReq = 0, resolvedReq = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status == "Pending") pendingReq++;
        else if (requests[i].status == "Resolved") resolvedReq++;
    }

    cout << "\n=========================================\n";
    cout << "            CITY STATISTICS\n";
    cout << "=========================================\n";
    cout << "Total Roads         : " << roadCount << "\n";
    cout << "High Traffic Roads  : " << highTraffic << "\n";
    cout << "Public Facilities   : " << facilityCount << "\n";
    cout << "Emergency Units     : " << unitCount << "\n";
    cout << "Pending Requests    : " << pendingReq << "\n";
    cout << "Resolved Requests   : " << resolvedReq << "\n";
    cout << "=========================================\n";
}

// =========================================================
// MODULE 7: SEARCH AND SORT ALGORITHMS
// =========================================================
// Linear Search: O(n) - works on unsorted arrays
int linearSearchRoadByID(Road roads[], int count, int targetID) {
    for (int i = 0; i < count; i++) {
        if (roads[i].id == targetID) {
            return i;
        }
    }
    return -1;
}

// Binary Search: O(log n) - requires array to be sorted by ID first
int binarySearchRoadByID(Road roads[], int count, int targetID) {
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (roads[mid].id == targetID) return mid;
        else if (roads[mid].id < targetID) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Bubble Sort by ID: O(n^2)
void bubbleSortRoadsByID(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (roads[j].id > roads[j + 1].id) {
                Road temp = roads[j];
                roads[j] = roads[j + 1];
                roads[j + 1] = temp;
            }
        }
    }
}

// Selection Sort by Name: O(n^2)
void selectionSortRoadsByName(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (roads[j].name < roads[minIdx].name) {
                minIdx = j;
            }
        }
        Road temp = roads[minIdx];
        roads[minIdx] = roads[i];
        roads[i] = temp;
    }
}

// Insertion Sort by Condition (Status): O(n^2)
void insertionSortRoadsByCondition(Road roads[], int count) {
    for (int i = 1; i < count; i++) {
        Road key = roads[i];
        int j = i - 1;
        while (j >= 0 && roads[j].condition > key.condition) {
            roads[j + 1] = roads[j];
            j--;
        }
        roads[j + 1] = key;
    }
}

void searchAndSortMenu(Road roads[], int roadCount) {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "         SEARCH & SORT CENTER\n";
        cout << "=========================================\n";
        cout << "[1] Linear Search (Road by ID)\n";
        cout << "[2] Binary Search (Auto-sorts by ID first)\n";
        cout << "[3] Sort by ID (Bubble Sort)\n";
        cout << "[4] Sort by Name (Selection Sort)\n";
        cout << "[5] Sort by Status/Condition (Insertion Sort)\n";
        cout << "[0] Back\n";
        choice = getValidInt("Enter choice: ", 0, 5);

        if (choice == 1) {
            int id = getValidInt("Enter Road ID to search: ", 100, 999);
            int idx = linearSearchRoadByID(roads, roadCount, id);
            if (idx != -1) {
                cout << "Found via Linear Search: " << roads[idx].name
                     << " (" << roads[idx].location << ") - Traffic: " << roads[idx].trafficLevel << "\n";
            } else {
                cout << "Road not found.\n";
            }
        } else if (choice == 2) {
            bubbleSortRoadsByID(roads, roadCount); // Binary search requires sorted data
            int id = getValidInt("Enter Road ID to search: ", 100, 999);
            int idx = binarySearchRoadByID(roads, roadCount, id);
            if (idx != -1) {
                cout << "Found via Binary Search: " << roads[idx].name
                     << " (" << roads[idx].location << ") - Condition: " << roads[idx].condition << "\n";
            } else {
                cout << "Road not found.\n";
            }
        } else if (choice == 3) {
            bubbleSortRoadsByID(roads, roadCount);
            cout << "Roads sorted by ID using Bubble Sort!\n";
            viewRoads(roads, roadCount);
        } else if (choice == 4) {
            selectionSortRoadsByName(roads, roadCount);
            cout << "Roads sorted by Name using Selection Sort!\n";
            viewRoads(roads, roadCount);
        } else if (choice == 5) {
            insertionSortRoadsByCondition(roads, roadCount);
            cout << "Roads sorted by Condition using Insertion Sort!\n";
            viewRoads(roads, roadCount);
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 8: SYSTEM INFORMATION
// =========================================================
void showSystemInfo() {
    cout << "\n=========================================\n";
    cout << "           SYSTEM INFORMATION\n";
    cout << "=========================================\n";
    cout << "Project : Smart City Infrastructure System\n";
    cout << "Structures: Arrays of Structs, 2D Matrix, Pointers, Dynamic Arrays\n";
    cout << "Complexity Summary:\n";
    cout << "  - Array Access by Index : O(1)\n";
    cout << "  - Linear Search         : O(n)\n";
    cout << "  - Binary Search         : O(log n)\n";
    cout << "  - Bubble/Select/Insert  : O(n^2)\n";
    cout << "  - 2D Matrix Traversal   : O(R * C)\n";
    cout << "=========================================\n";
}