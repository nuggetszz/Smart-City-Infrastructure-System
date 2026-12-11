#include <iostream>
#include <iomanip>
#include <limits>
#include "modules.h"

using namespace std;

// =========================================================
// INPUT VALIDATION HELPER
// =========================================================
int getValidInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[Error] Invalid input. Please enter a valid number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// =========================================================
// DYNAMIC ARRAY RESIZE HELPERS
// =========================================================
template <typename T>
void resizeArray(T* &arr, int count, int &capacity) {
    int newCapacity = capacity * 2;
    T* temp = new T[newCapacity];
    for (int i = 0; i < count; i++) {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
    capacity = newCapacity;
}

// =========================================================
// MODULE 1: ROAD & TRANSPORTATION MANAGEMENT
// =========================================================
void manageRoads(Road* &roads, int &count, int &capacity) {
    int choice;
    do {
        cout << "\n--- [1] ROAD & TRANSPORTATION MANAGEMENT ---\n";
        cout << "[1] Add Road\n";
        cout << "[2] View All Roads\n";
        cout << "[3] Update Road Status/Congestion\n";
        cout << "[4] Delete Road\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                resizeArray(roads, count, capacity);
            }
            Road r;
            r.id = getValidInt("Enter Road ID: ");
            cout << "Enter Road Name: ";
            getline(cin, r.name);
            cout << "Enter District (e.g., District A): ";
            getline(cin, r.district);
            r.congestionLevel = getValidInt("Enter Congestion Level (1-10): ");
            cout << "Enter Status (Good / Under Repair / Closed): ";
            getline(cin, r.status);

            roads[count++] = r;
            cout << "[Success] Road record added.\n";
        } 
        else if (choice == 2) {
            if (count == 0) {
                cout << "No road records available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(20) << "Name"
                     << setw(14) << "District" << setw(12) << "Traffic"
                     << setw(15) << "Status" << "\n";
                cout << string(69, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << roads[i].id
                         << setw(20) << roads[i].name
                         << setw(14) << roads[i].district
                         << setw(12) << roads[i].congestionLevel
                         << setw(15) << roads[i].status << "\n";
                }
            }
        } 
        else if (choice == 3) {
            int id = getValidInt("Enter Road ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (roads[i].id == id) {
                    roads[i].congestionLevel = getValidInt("Enter New Congestion Level (1-10): ");
                    cout << "Enter New Status: ";
                    getline(cin, roads[i].status);
                    cout << "[Success] Road updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "[Info] Road ID not found.\n";
        } 
        else if (choice == 4) {
            int id = getValidInt("Enter Road ID to delete: ");
            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (roads[i].id == id) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                for (int i = idx; i < count - 1; i++) {
                    roads[i] = roads[i + 1];
                }
                count--;
                cout << "[Success] Road deleted.\n";
            } else {
                cout << "[Info] Road ID not found.\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 2: PUBLIC FACILITY MANAGEMENT
// =========================================================
void manageFacilities(Facility* &facilities, int &count, int &capacity) {
    int choice;
    do {
        cout << "\n--- [2] PUBLIC FACILITY MANAGEMENT ---\n";
        cout << "[1] Add Facility\n";
        cout << "[2] View All Facilities\n";
        cout << "[3] Update Facility Status\n";
        cout << "[4] Delete Facility\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                resizeArray(facilities, count, capacity);
            }
            Facility f;
            f.id = getValidInt("Enter Facility ID: ");
            cout << "Enter Facility Name: ";
            getline(cin, f.name);
            cout << "Enter Type (Hospital / School / Park): ";
            getline(cin, f.type);
            cout << "Enter District: ";
            getline(cin, f.district);
            f.capacity = getValidInt("Enter Capacity: ");
            cout << "Enter Status (Open / Full / Closed): ";
            getline(cin, f.status);

            facilities[count++] = f;
            cout << "[Success] Facility added.\n";
        } 
        else if (choice == 2) {
            if (count == 0) {
                cout << "No facility records available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(24) << "Name"
                     << setw(12) << "Type" << setw(14) << "District"
                     << setw(10) << "Cap" << setw(12) << "Status" << "\n";
                cout << string(80, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << facilities[i].id
                         << setw(24) << facilities[i].name
                         << setw(12) << facilities[i].type
                         << setw(14) << facilities[i].district
                         << setw(10) << facilities[i].capacity
                         << setw(12) << facilities[i].status << "\n";
                }
            }
        } 
        else if (choice == 3) {
            int id = getValidInt("Enter Facility ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (facilities[i].id == id) {
                    cout << "Enter New Status (Open / Full / Closed): ";
                    getline(cin, facilities[i].status);
                    cout << "[Success] Facility updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "[Info] Facility ID not found.\n";
        } 
        else if (choice == 4) {
            int id = getValidInt("Enter Facility ID to delete: ");
            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (facilities[i].id == id) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                for (int i = idx; i < count - 1; i++) {
                    facilities[i] = facilities[i + 1];
                }
                count--;
                cout << "[Success] Facility deleted.\n";
            } else {
                cout << "[Info] Facility ID not found.\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 3: EMERGENCY SERVICE MANAGEMENT
// =========================================================
void manageEmergencies(EmergencyUnit* &units, int &count, int &capacity) {
    int choice;
    do {
        cout << "\n--- [3] EMERGENCY SERVICE MANAGEMENT ---\n";
        cout << "[1] Add Emergency Unit\n";
        cout << "[2] View All Units\n";
        cout << "[3] Dispatch / Update Unit\n";
        cout << "[4] Delete Unit\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                resizeArray(units, count, capacity);
            }
            EmergencyUnit u;
            u.id = getValidInt("Enter Unit ID: ");
            cout << "Enter Unit Type (Ambulance / Fire Truck / Police Patrol): ";
            getline(cin, u.unitType);
            cout << "Enter District: ";
            getline(cin, u.district);
            cout << "Enter Status (Available / Dispatched): ";
            getline(cin, u.status);
            cout << "Enter Mission: ";
            getline(cin, u.mission);

            units[count++] = u;
            cout << "[Success] Emergency unit added.\n";
        } 
        else if (choice == 2) {
            if (count == 0) {
                cout << "No emergency units available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(18) << "Unit Type"
                     << setw(14) << "District" << setw(14) << "Status"
                     << setw(18) << "Mission" << "\n";
                cout << string(72, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << units[i].id
                         << setw(18) << units[i].unitType
                         << setw(14) << units[i].district
                         << setw(14) << units[i].status
                         << setw(18) << units[i].mission << "\n";
                }
            }
        } 
        else if (choice == 3) {
            int id = getValidInt("Enter Unit ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (units[i].id == id) {
                    cout << "Enter New Status (Available / Dispatched): ";
                    getline(cin, units[i].status);
                    cout << "Enter New Mission: ";
                    getline(cin, units[i].mission);
                    cout << "[Success] Emergency unit updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "[Info] Unit ID not found.\n";
        } 
        else if (choice == 4) {
            int id = getValidInt("Enter Unit ID to delete: ");
            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (units[i].id == id) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                for (int i = idx; i < count - 1; i++) {
                    units[i] = units[i + 1];
                }
                count--;
                cout << "[Success] Emergency unit deleted.\n";
            } else {
                cout << "[Info] Unit ID not found.\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 4: UTILITY MONITORING
// =========================================================
void manageUtilities(Utility* &utilities, int &count, int &capacity) {
    int choice;
    do {
        cout << "\n--- [4] UTILITY MONITORING ---\n";
        cout << "[1] Add Utility Record\n";
        cout << "[2] View All Utilities\n";
        cout << "[3] Update Utility Load/Status\n";
        cout << "[4] Delete Utility Record\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                resizeArray(utilities, count, capacity);
            }
            Utility ut;
            ut.id = getValidInt("Enter Utility ID: ");
            cout << "Enter Utility Type (Water / Electricity / Waste): ";
            getline(cin, ut.utilityType);
            cout << "Enter District: ";
            getline(cin, ut.district);
            cout << "Enter Status (Normal / Warning / Critical): ";
            getline(cin, ut.status);
            ut.usagePercent = getValidInt("Enter Usage Percentage (0-100): ");

            utilities[count++] = ut;
            cout << "[Success] Utility record added.\n";
        } 
        else if (choice == 2) {
            if (count == 0) {
                cout << "No utility records available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(16) << "Type"
                     << setw(14) << "District" << setw(12) << "Status"
                     << setw(10) << "Usage%" << "\n";
                cout << string(60, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << utilities[i].id
                         << setw(16) << utilities[i].utilityType
                         << setw(14) << utilities[i].district
                         << setw(12) << utilities[i].status
                         << setw(10) << utilities[i].usagePercent << "\n";
                }
            }
        } 
        else if (choice == 3) {
            int id = getValidInt("Enter Utility ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (utilities[i].id == id) {
                    utilities[i].usagePercent = getValidInt("Enter New Usage Percentage (0-100): ");
                    cout << "Enter New Status (Normal / Warning / Critical): ";
                    getline(cin, utilities[i].status);
                    cout << "[Success] Utility updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "[Info] Utility ID not found.\n";
        } 
        else if (choice == 4) {
            int id = getValidInt("Enter Utility ID to delete: ");
            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (utilities[i].id == id) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                for (int i = idx; i < count - 1; i++) {
                    utilities[i] = utilities[i + 1];
                }
                count--;
                cout << "[Success] Utility deleted.\n";
            } else {
                cout << "[Info] Utility ID not found.\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 5: CITIZEN SERVICE REQUESTS
// =========================================================
void manageRequests(Request* &requests, int &count, int &capacity) {
    int choice;
    do {
        cout << "\n--- [5] CITIZEN SERVICE REQUESTS ---\n";
        cout << "[1] Submit New Request\n";
        cout << "[2] View All Requests\n";
        cout << "[3] Update Request Status\n";
        cout << "[4] Delete Request\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (count == capacity) {
                resizeArray(requests, count, capacity);
            }
            Request req;
            req.id = getValidInt("Enter Request ID: ");
            cout << "Enter Citizen Name: ";
            getline(cin, req.citizenName);
            cout << "Enter Issue Description: ";
            getline(cin, req.issue);
            cout << "Enter District: ";
            getline(cin, req.district);
            cout << "Enter Priority (Low / Medium / High): ";
            getline(cin, req.priority);
            req.status = "Pending";

            requests[count++] = req;
            cout << "[Success] Citizen request logged.\n";
        } 
        else if (choice == 2) {
            if (count == 0) {
                cout << "No citizen requests available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(18) << "Citizen"
                     << setw(20) << "Issue" << setw(13) << "District"
                     << setw(10) << "Priority" << setw(14) << "Status" << "\n";
                cout << string(83, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << requests[i].id
                         << setw(18) << requests[i].citizenName
                         << setw(20) << requests[i].issue
                         << setw(13) << requests[i].district
                         << setw(10) << requests[i].priority
                         << setw(14) << requests[i].status << "\n";
                }
            }
        } 
        else if (choice == 3) {
            int id = getValidInt("Enter Request ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (requests[i].id == id) {
                    cout << "Enter New Status (Pending / In Progress / Resolved): ";
                    getline(cin, requests[i].status);
                    cout << "[Success] Request status updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "[Info] Request ID not found.\n";
        } 
        else if (choice == 4) {
            int id = getValidInt("Enter Request ID to delete: ");
            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (requests[i].id == id) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                for (int i = idx; i < count - 1; i++) {
                    requests[i] = requests[i + 1];
                }
                count--;
                cout << "[Success] Request deleted.\n";
            } else {
                cout << "[Info] Request ID not found.\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 6: CITY STATISTICS & 2D ZONE MATRIX
// =========================================================
void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facilityCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilityCount,
    const Request requests[], int requestCount,
    int cityGrid[GRID_ROWS][GRID_COLS]
) {
    cout << "\n=========================================\n";
    cout << "        [6] CITY STATISTICS REPORT       \n";
    cout << "=========================================\n";
    cout << "Total Monitored Roads       : " << roadCount << "\n";
    cout << "Total Public Facilities     : " << facilityCount << "\n";
    cout << "Total Emergency Units       : " << unitCount << "\n";
    cout << "Total Utility Networks      : " << utilityCount << "\n";
    cout << "Total Citizen Requests      : " << requestCount << "\n";

    // Reset and populate 2D matrix based on active district records
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            cityGrid[r][c] = 0;
        }
    }

    auto mapDistrictRow = [](const string &d) -> int {
        if (d == "District A") return 0;
        if (d == "District B") return 1;
        if (d == "District C") return 2;
        return 3; // District D / Other
    };

    for (int i = 0; i < roadCount; i++)      cityGrid[mapDistrictRow(roads[i].district)][0]++;
    for (int i = 0; i < facilityCount; i++)  cityGrid[mapDistrictRow(facilities[i].district)][1]++;
    for (int i = 0; i < unitCount; i++)      cityGrid[mapDistrictRow(units[i].district)][2]++;
    for (int i = 0; i < requestCount; i++)   cityGrid[mapDistrictRow(requests[i].district)][3]++;

    cout << "\n--- 2D CITY INFRASTRUCTURE MATRIX (Districts x Sectors) ---\n";
    cout << left << setw(14) << "District"
         << setw(10) << "Roads"
         << setw(12) << "Facilities"
         << setw(10) << "Units"
         << setw(10) << "Requests" << "\n";
    cout << string(56, '-') << "\n";

    string districtLabels[GRID_ROWS] = {"District A", "District B", "District C", "District D"};
    for (int r = 0; r < GRID_ROWS; r++) {
        cout << left << setw(14) << districtLabels[r];
        for (int c = 0; c < GRID_COLS; c++) {
            cout << setw(11) << cityGrid[r][c];
        }
        cout << "\n";
    }
}

// =========================================================
// MODULE 7: SEARCH AND SORT RECORDS
// =========================================================
void sortRoadsById(Road roads[], int count) {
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

void sortRoadsByCongestion(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (roads[j].congestionLevel > roads[maxIdx].congestionLevel) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Road temp = roads[i];
            roads[i] = roads[maxIdx];
            roads[maxIdx] = temp;
        }
    }
}

int binarySearchRoadById(const Road roads[], int count, int targetId) {
    int left = 0;
    int right = count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (roads[mid].id == targetId) return mid;
        if (roads[mid].id < targetId) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void searchAndSortMenu(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    Request requests[], int requestCount
) {
    int choice;
    do {
        cout << "\n--- [7] SEARCH AND SORT RECORDS ---\n";
        cout << "[1] Sort Roads by ID (Bubble Sort - Ascending)\n";
        cout << "[2] Sort Roads by Congestion Level (Selection Sort - Highest First)\n";
        cout << "[3] Binary Search Road by ID\n";
        cout << "[4] Linear Search Across All Modules by District\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            if (roadCount == 0) {
                cout << "No road records to sort.\n";
            } else {
                sortRoadsById(roads, roadCount);
                cout << "[Success] Roads sorted by ID in ascending order.\n";
            }
        } 
        else if (choice == 2) {
            if (roadCount == 0) {
                cout << "No road records to sort.\n";
            } else {
                sortRoadsByCongestion(roads, roadCount);
                cout << "[Success] Roads sorted by congestion level (highest first).\n";
            }
        } 
        else if (choice == 3) {
            if (roadCount == 0) {
                cout << "No road records available to search.\n";
            } else {
                sortRoadsById(roads, roadCount); // Ensure sorted invariant for Binary Search
                int targetId = getValidInt("Enter Road ID to search: ");
                int idx = binarySearchRoadById(roads, roadCount, targetId);
                if (idx != -1) {
                    cout << "[Found] ID: " << roads[idx].id
                         << " | Name: " << roads[idx].name
                         << " | District: " << roads[idx].district
                         << " | Congestion: " << roads[idx].congestionLevel
                         << " | Status: " << roads[idx].status << "\n";
                } else {
                    cout << "[Info] Road ID " << targetId << " not found.\n";
                }
            }
        } 
        else if (choice == 4) {
            string district;
            cout << "Enter District to search (e.g., District A): ";
            getline(cin, district);
            int matches = 0;

            for (int i = 0; i < roadCount; i++) {
                if (roads[i].district == district) {
                    cout << "[Road] #" << roads[i].id << " - " << roads[i].name << " (" << roads[i].status << ")\n";
                    matches++;
                }
            }
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i].district == district) {
                    cout << "[Facility] #" << facilities[i].id << " - " << facilities[i].name << " (" << facilities[i].status << ")\n";
                    matches++;
                }
            }
            for (int i = 0; i < unitCount; i++) {
                if (units[i].district == district) {
                    cout << "[Emergency] #" << units[i].id << " - " << units[i].unitType << " (" << units[i].status << ")\n";
                    matches++;
                }
            }
            for (int i = 0; i < utilityCount; i++) {
                if (utilities[i].district == district) {
                    cout << "[Utility] #" << utilities[i].id << " - " << utilities[i].utilityType << " (" << utilities[i].status << ")\n";
                    matches++;
                }
            }
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].district == district) {
                    cout << "[Request] #" << requests[i].id << " - " << requests[i].issue << " (" << requests[i].status << ")\n";
                    matches++;
                }
            }

            if (matches == 0) {
                cout << "[Info] No records found for " << district << ".\n";
            }
        }
    } while (choice != 0);
}

// =========================================================
// MODULE 8: SYSTEM INFORMATION
// =========================================================
void showSystemInfo(
    int roadCount, int roadCap,
    int facilityCount, int facilityCap,
    int unitCount, int unitCap,
    int utilityCount, int utilityCap,
    int requestCount, int requestCap
) {
    cout << "\n=========================================\n";
    cout << "         [8] SYSTEM INFORMATION          \n";
    cout << "=========================================\n";
    cout << "Project Name   : Smart City Infrastructure System\n";
    cout << "Language       : C++ (Modular Header/Source Architecture)\n";
    cout << "Data Structures: Structs, Pointers, Dynamic Arrays, 2D Matrix\n";
    cout << "Algorithms     : Linear Search, Binary Search, Bubble & Selection Sort\n\n";
    cout << "--- Dynamic Heap Memory Allocation Status ---\n";
    cout << "Roads          : " << roadCount << " / " << roadCap << " slots used\n";
    cout << "Facilities     : " << facilityCount << " / " << facilityCap << " slots used\n";
    cout << "Emergency Units: " << unitCount << " / " << unitCap << " slots used\n";
    cout << "Utilities      : " << utilityCount << " / " << utilityCap << " slots used\n";
    cout << "Requests       : " << requestCount << " / " << requestCap << " slots used\n";
}
