#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>
#include "modules.h"

using namespace std;

// INPUT VALIDATION HELPERS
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

int getValidIntInRange(const string &prompt, int minVal, int maxVal) {
    while (true) {
        int value = getValidInt(prompt);
        if (value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "[Error] Value must be between " << minVal << " and " << maxVal << ".\n";
    }
}

string getValidDistrict(const string &prompt) {
    string d;
    while (true) {
        cout << prompt;
        getline(cin, d);
        if (!d.empty()) {
            d[0] = toupper(static_cast<unsigned char>(d[0]));
        }
        if (d == "D1" || d == "D2" || d == "D3" || d == "D4" || d == "D5" || d == "D6") {
            return d;
        }
        cout << "[Error] Invalid district. Please enter D1, D2, D3, D4, D5, or D6.\n";
    }
}

// GENERIC DUPLICATE ID CHECKER
template <typename T>
bool isIdExists(const T arr[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (arr[i].id == id) return true;
    }
    return false;
}

// DYNAMIC ARRAY RESIZE HELPER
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

// ROAD & TRANSPORTATION MANAGEMENT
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
            while (true) {
                r.id = getValidInt("Enter Road ID: ");
                if (!isIdExists(roads, count, r.id)) break;
                cout << "[Error] Road ID " << r.id << " already exists. Please enter a unique ID.\n";
            }
            cout << "Enter Road Name: ";
            getline(cin, r.name);
            r.district = getValidDistrict("Enter District (D1 to D6): ");
            r.congestionLevel = getValidIntInRange("Enter Traffic Level (1-10): ", 1, 10);
            cout << "Enter Status (Open / Maintenance / Closed): ";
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
                    roads[i].congestionLevel = getValidIntInRange("Enter New Traffic Level (1-10): ", 1, 10);
                    cout << "Enter New Status (Open / Maintenance / Closed): ";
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

// PUBLIC FACILITY MANAGEMENT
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
            while (true) {
                f.id = getValidInt("Enter Facility ID: ");
                if (!isIdExists(facilities, count, f.id)) break;
                cout << "[Error] Facility ID " << f.id << " already exists. Please enter a unique ID.\n";
            }
            cout << "Enter Facility Name: ";
            getline(cin, f.name);
            cout << "Enter Type (Hospital / School / Park): ";
            getline(cin, f.type);
            f.district = getValidDistrict("Enter District (D1 to D6): ");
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

// EMERGENCY SERVICE MANAGEMENT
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
            while (true) {
                u.id = getValidInt("Enter Unit ID: ");
                if (!isIdExists(units, count, u.id)) break;
                cout << "[Error] Unit ID " << u.id << " already exists. Please enter a unique ID.\n";
            }
            cout << "Enter Unit Type (Ambulance / Fire Truck / Police Patrol): ";
            getline(cin, u.unitType);
            u.district = getValidDistrict("Enter District (D1 to D6): ");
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

// UTILITY MONITORING
void displayUtilityThresholds() {
    cout << "\n===========================================================================\n";
    cout << "                 UTILITY STATUS CLASSIFICATION THRESHOLDS                  \n";
    cout << "===========================================================================\n";
    cout << " " << left << setw(15) << "Utility Type"
         << setw(16) << "Usage Range"
         << setw(18) << "Assigned Status"
         << "Operational Condition\n";
    cout << "---------------------------------------------------------------------------\n";
    cout << " " << left << setw(15) << "Water"        << setw(16) << "0% - 29%"    << setw(18) << "Critical Low"  << "Severe supply shortage\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "30% - 49%"   << setw(18) << "Warning Low"   << "Below optimal reserve\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "50% - 85%"   << setw(18) << "Normal"        << "Balanced distribution\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "86% - 94%"   << setw(18) << "Warning High"  << "Approaching peak load\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "95% - 100%"  << setw(18) << "Critical High" << "System overload risk\n";
    cout << "---------------------------------------------------------------------------\n";
    cout << " " << left << setw(15) << "Electricity"  << setw(16) << "0% - 80%"    << setw(18) << "Normal"        << "Stable grid demand\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "81% - 94%"   << setw(18) << "Warning"       << "High grid strain\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "95% - 100%"  << setw(18) << "Critical"      << "Blackout / overload alert\n";
    cout << "---------------------------------------------------------------------------\n";
    cout << " " << left << setw(15) << "Waste"        << setw(16) << "0% - 69%"    << setw(18) << "Normal"        << "Sufficient bin capacity\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "70% - 89%"   << setw(18) << "Warning"       << "Collection dispatch needed\n";
    cout << " " << left << setw(15) << ""             << setw(16) << "90% - 100%"  << setw(18) << "Critical"      << "Overflow / full capacity\n";
    cout << "===========================================================================\n";
}

string getValidUtilityType(const string &prompt) {
    string t;
    while (true) {
        cout << prompt;
        getline(cin, t);
        for (size_t i = 0; i < t.length(); i++) {
            t[i] = tolower(static_cast<unsigned char>(t[i]));
        }
        if (t == "water") return "Water";
        if (t == "electricity") return "Electricity";
        if (t == "waste") return "Waste";
        cout << "[Error] Invalid utility type. Please enter Water, Electricity, or Waste.\n";
    }
}

string determineUtilityStatus(const string &type, int usage) {
    if (type == "Water") {
        if (usage <= 29) return "Critical Low";
        if (usage <= 49) return "Warning Low";
        if (usage <= 85) return "Normal";
        if (usage <= 94) return "Warning High";
        return "Critical High";
    }
    else if (type == "Electricity") {
        if (usage <= 80) return "Normal";
        if (usage <= 94) return "Warning";
        return "Critical";
    }
    else { // Waste
        if (usage <= 69) return "Normal";
        if (usage <= 89) return "Warning";
        return "Critical";
    }
}

void manageUtilities(Utility* &utilities, int &count, int &capacity) {
    int choice;
    do {
        displayUtilityThresholds();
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
            while (true) {
                ut.id = getValidInt("Enter Utility ID: ");
                if (!isIdExists(utilities, count, ut.id)) break;
                cout << "[Error] Utility ID " << ut.id << " already exists. Please enter a unique ID.\n";
            }
            ut.utilityType = getValidUtilityType("Enter Utility Type (Water / Electricity / Waste): ");
            ut.district = getValidDistrict("Enter District (D1 to D6): ");
            ut.usagePercent = getValidIntInRange("Enter Usage Percentage (0-100): ", 0, 100);
            ut.status = determineUtilityStatus(ut.utilityType, ut.usagePercent);

            utilities[count++] = ut;
            cout << "[Success] Utility record added. Auto-Assigned Status: " << ut.status << "\n";
        }
        else if (choice == 2) {
            if (count == 0) {
                cout << "No utility records available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(16) << "Type"
                     << setw(12) << "District" << setw(16) << "Status"
                     << setw(10) << "Usage%" << "\n";
                cout << string(62, '-') << "\n";
                for (int i = 0; i < count; i++) {
                    cout << left << setw(8) << utilities[i].id
                         << setw(16) << utilities[i].utilityType
                         << setw(12) << utilities[i].district
                         << setw(16) << utilities[i].status
                         << setw(10) << utilities[i].usagePercent << "\n";
                }
            }
        }
        else if (choice == 3) {
            int id = getValidInt("Enter Utility ID to update: ");
            bool found = false;
            for (int i = 0; i < count; i++) {
                if (utilities[i].id == id) {
                    utilities[i].usagePercent = getValidIntInRange("Enter New Usage Percentage (0-100): ", 0, 100);
                    utilities[i].status = determineUtilityStatus(utilities[i].utilityType, utilities[i].usagePercent);
                    cout << "[Success] Utility updated. New Auto-Assigned Status: " << utilities[i].status << "\n";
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

// CITIZEN SERVICE REQUESTS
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
            while (true) {
                req.id = getValidInt("Enter Request ID: ");
                if (!isIdExists(requests, count, req.id)) break;
                cout << "[Error] Request ID " << req.id << " already exists. Please enter a unique ID.\n";
            }
            cout << "Enter Citizen Name: ";
            getline(cin, req.citizenName);
            cout << "Enter Issue Description: ";
            getline(cin, req.issue);
            req.district = getValidDistrict("Enter District (D1 to D6): ");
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
                    cout << "Enter New Status (Pending / In Progress / Done): ";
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

// CITY STATISTICS & MATRIX
void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facilityCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilityCount,
    const Request requests[], int requestCount,
    int cityGrid[GRID_ROWS][GRID_COLUMNS]
) {
    cout << "\n=========================================\n";
    cout << "        [6] CITY STATISTICS REPORT       \n";
    cout << "=========================================\n";
    cout << "Total Monitored Roads       : " << roadCount << "\n";
    cout << "Total Public Facilities     : " << facilityCount << "\n";
    cout << "Total Emergency Units       : " << unitCount << "\n";
    cout << "Total Utility Networks      : " << utilityCount << "\n";
    cout << "Total Citizen Requests      : " << requestCount << "\n";

    // Reset and populate 6x4 matrix (D1-D6 x 4 Sectors)
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLUMNS; c++) {
            cityGrid[r][c] = 0;
        }
    }

    auto mapDistrictRow = [](const string &d) -> int {
        if (d == "D1") return 0;
        if (d == "D2") return 1;
        if (d == "D3") return 2;
        if (d == "D4") return 3;
        if (d == "D5") return 4;
        return 5; // D6
    };

    for (int i = 0; i < roadCount; i++)      cityGrid[mapDistrictRow(roads[i].district)][0]++;
    for (int i = 0; i < facilityCount; i++)  cityGrid[mapDistrictRow(facilities[i].district)][1]++;
    for (int i = 0; i < unitCount; i++)      cityGrid[mapDistrictRow(units[i].district)][2]++;
    for (int i = 0; i < requestCount; i++)   cityGrid[mapDistrictRow(requests[i].district)][3]++;

    cout << "\n--- 2D CITY INFRASTRUCTURE MATRIX (D1-D6 x Sectors) ---\n";
    cout << left << setw(12) << "District"
         << setw(10) << "Roads"
         << setw(12) << "Facilities"
         << setw(10) << "Units"
         << setw(10) << "Requests" << "\n";
    cout << string(54, '-') << "\n";

    string districtLabels[GRID_ROWS] = {"D1", "D2", "D3", "D4", "D5", "D6"};
    for (int r = 0; r < GRID_ROWS; r++) {
        cout << left << setw(12) << districtLabels[r];
        for (int c = 0; c < GRID_COLUMNS; c++) {
            cout << setw(11) << cityGrid[r][c];
        }
        cout << "\n";
    }
}

// SEARCH AND SORT RECORDS
template <typename T>
void sortByIdAsc(T arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

template <typename T>
int binarySearchById(const T arr[], int count, int targetId) {
    int left = 0;
    int right = count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid].id == targetId) return mid;
        if (arr[mid].id < targetId) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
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

void sortFacilitiesByCapacity(Facility facilities[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (facilities[j].capacity > facilities[maxIdx].capacity) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Facility temp = facilities[i];
            facilities[i] = facilities[maxIdx];
            facilities[maxIdx] = temp;
        }
    }
}

void sortUtilitiesByUsage(Utility utilities[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (utilities[j].usagePercent > utilities[maxIdx].usagePercent) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Utility temp = utilities[i];
            utilities[i] = utilities[maxIdx];
            utilities[maxIdx] = temp;
        }
    }
}

void sortRequestsByPriority(Request requests[], int count) {
    auto rank = [](const string &p) -> int {
        if (p == "High" || p == "high") return 3;
        if (p == "Medium" || p == "medium") return 2;
        return 1;
    };
    for (int i = 0; i < count - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (rank(requests[j].priority) > rank(requests[maxIdx].priority)) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Request temp = requests[i];
            requests[i] = requests[maxIdx];
            requests[maxIdx] = temp;
        }
    }
}

void displayAllModules(
    const Road roads[], int roadCount,
    const Facility facilities[], int facilityCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilityCount,
    const Request requests[], int requestCount
) {
    cout << "\n=====================================================================\n";
    cout << " Total Monitored Roads (" << roadCount << ")\n";
    cout << "---------------------------------------------------------------------\n";
    if (roadCount == 0) {
        cout << "  No records found.\n";
    } else {
        cout << "  " << left << setw(8) << "ID" << setw(20) << "Name"
             << setw(12) << "District" << setw(12) << "Traffic"
             << setw(15) << "Status" << "\n";
        for (int i = 0; i < roadCount; i++) {
            cout << "  " << left << setw(8) << roads[i].id << setw(20) << roads[i].name
                 << setw(12) << roads[i].district << setw(12) << roads[i].congestionLevel
                 << setw(15) << roads[i].status << "\n";
        }
    }

    cout << "\n=====================================================================\n";
    cout << " Total Public Facilities (" << facilityCount << ")\n";
    cout << "---------------------------------------------------------------------\n";
    if (facilityCount == 0) {
        cout << "  No records found.\n";
    } else {
        cout << "  " << left << setw(8) << "ID" << setw(20) << "Name"
             << setw(12) << "Type" << setw(12) << "District"
             << setw(8) << "Cap" << setw(12) << "Status" << "\n";
        for (int i = 0; i < facilityCount; i++) {
            cout << "  " << left << setw(8) << facilities[i].id << setw(20) << facilities[i].name
                 << setw(12) << facilities[i].type << setw(12) << facilities[i].district
                 << setw(8) << facilities[i].capacity << setw(12) << facilities[i].status << "\n";
        }
    }

    cout << "\n=====================================================================\n";
    cout << " Total Emergency Units (" << unitCount << ")\n";
    cout << "---------------------------------------------------------------------\n";
    if (unitCount == 0) {
        cout << "  No records found.\n";
    } else {
        cout << "  " << left << setw(8) << "ID" << setw(18) << "Unit Type"
             << setw(12) << "District" << setw(14) << "Status"
             << setw(16) << "Mission" << "\n";
        for (int i = 0; i < unitCount; i++) {
            cout << "  " << left << setw(8) << units[i].id << setw(18) << units[i].unitType
                 << setw(12) << units[i].district << setw(14) << units[i].status
                 << setw(16) << units[i].mission << "\n";
        }
    }

    cout << "\n=====================================================================\n";
    cout << " Total Utility Networks (" << utilityCount << ")\n";
    cout << "---------------------------------------------------------------------\n";
    if (utilityCount == 0) {
        cout << "  No records found.\n";
    } else {
        cout << "  " << left << setw(8) << "ID" << setw(14) << "Type"
             << setw(12) << "District" << setw(10) << "Usage%"
             << setw(16) << "Status" << "\n";
        for (int i = 0; i < utilityCount; i++) {
            cout << "  " << left << setw(8) << utilities[i].id << setw(14) << utilities[i].utilityType
                 << setw(12) << utilities[i].district << setw(10) << utilities[i].usagePercent
                 << setw(16) << utilities[i].status << "\n";
        }
    }

    cout << "\n=====================================================================\n";
    cout << " Total Citizen Requests (" << requestCount << ")\n";
    cout << "---------------------------------------------------------------------\n";
    if (requestCount == 0) {
        cout << "  No records found.\n";
    } else {
        cout << "  " << left << setw(8) << "ID" << setw(16) << "Citizen"
             << setw(18) << "Issue" << setw(12) << "District"
             << setw(10) << "Priority" << setw(12) << "Status" << "\n";
        for (int i = 0; i < requestCount; i++) {
            cout << "  " << left << setw(8) << requests[i].id << setw(16) << requests[i].citizenName
                 << setw(18) << requests[i].issue << setw(12) << requests[i].district
                 << setw(10) << requests[i].priority << setw(12) << requests[i].status << "\n";
        }
    }
    cout << "=====================================================================\n";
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
        cout << "[1] Sort All Records by ID (Ascending)\n";
        cout << "[2] Sort All Records by Load / Priority (Highest First)\n";
        cout << "[3] Binary Search All Records by ID\n";
        cout << "[4] Linear Search Across All Modules by District\n";
        cout << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ");

        if (choice == 1) {
            sortByIdAsc(roads, roadCount);
            sortByIdAsc(facilities, facilityCount);
            sortByIdAsc(units, unitCount);
            sortByIdAsc(utilities, utilityCount);
            sortByIdAsc(requests, requestCount);

            cout << "\n[Success] All records sorted by ID (Ascending):\n";
            displayAllModules(roads, roadCount, facilities, facilityCount, units, unitCount, utilities, utilityCount, requests, requestCount);
        }
        else if (choice == 2) {
            sortRoadsByCongestion(roads, roadCount);
            sortFacilitiesByCapacity(facilities, facilityCount);
            sortByIdAsc(units, unitCount);
            sortUtilitiesByUsage(utilities, utilityCount);
            sortRequestsByPriority(requests, requestCount);

            cout << "\n[Success] All records sorted by Load / Priority (Highest First):\n";
            displayAllModules(roads, roadCount, facilities, facilityCount, units, unitCount, utilities, utilityCount, requests, requestCount);
        }
        else if (choice == 3) {
            int targetId = getValidInt("Enter ID to search across all modules: ");
            bool anyFound = false;

            sortByIdAsc(roads, roadCount);
            sortByIdAsc(facilities, facilityCount);
            sortByIdAsc(units, unitCount);
            sortByIdAsc(utilities, utilityCount);
            sortByIdAsc(requests, requestCount);

            cout << "\n=====================================================================\n";
            cout << " BINARY SEARCH RESULTS FOR ID: " << targetId << "\n";
            cout << "=====================================================================\n";

            cout << " Total Monitored Roads\n";
            cout << "---------------------------------------------------------------------\n";
            int rIdx = binarySearchById(roads, roadCount, targetId);
            if (rIdx != -1) {
                cout << "  " << left << setw(8) << "ID" << setw(20) << "Name"
                     << setw(12) << "District" << setw(12) << "Traffic"
                     << setw(15) << "Status" << "\n";
                cout << "  " << left << setw(8) << roads[rIdx].id << setw(20) << roads[rIdx].name
                     << setw(12) << roads[rIdx].district << setw(12) << roads[rIdx].congestionLevel
                     << setw(15) << roads[rIdx].status << "\n";
                anyFound = true;
            } else {
                cout << "  No matching record.\n";
            }

            cout << "\n Total Public Facilities\n";
            cout << "---------------------------------------------------------------------\n";
            int fIdx = binarySearchById(facilities, facilityCount, targetId);
            if (fIdx != -1) {
                cout << "  " << left << setw(8) << "ID" << setw(20) << "Name"
                     << setw(12) << "Type" << setw(12) << "District"
                     << setw(8) << "Cap" << setw(12) << "Status" << "\n";
                cout << "  " << left << setw(8) << facilities[fIdx].id << setw(20) << facilities[fIdx].name
                     << setw(12) << facilities[fIdx].type << setw(12) << facilities[fIdx].district
                     << setw(8) << facilities[fIdx].capacity << setw(12) << facilities[fIdx].status << "\n";
                anyFound = true;
            } else {
                cout << "  No matching record.\n";
            }

            cout << "\n Total Emergency Units\n";
            cout << "---------------------------------------------------------------------\n";
            int uIdx = binarySearchById(units, unitCount, targetId);
            if (uIdx != -1) {
                cout << "  " << left << setw(8) << "ID" << setw(18) << "Unit Type"
                     << setw(12) << "District" << setw(14) << "Status"
                     << setw(16) << "Mission" << "\n";
                cout << "  " << left << setw(8) << units[uIdx].id << setw(18) << units[uIdx].unitType
                     << setw(12) << units[uIdx].district << setw(14) << units[uIdx].status
                     << setw(16) << units[uIdx].mission << "\n";
                anyFound = true;
            } else {
                cout << "  No matching record.\n";
            }

            cout << "\n Total Utility Networks\n";
            cout << "---------------------------------------------------------------------\n";
            int utIdx = binarySearchById(utilities, utilityCount, targetId);
            if (utIdx != -1) {
                cout << "  " << left << setw(8) << "ID" << setw(14) << "Type"
                     << setw(12) << "District" << setw(10) << "Usage%"
                     << setw(16) << "Status" << "\n";
                cout << "  " << left << setw(8) << utilities[utIdx].id << setw(14) << utilities[utIdx].utilityType
                     << setw(12) << utilities[utIdx].district << setw(10) << utilities[utIdx].usagePercent
                     << setw(16) << utilities[utIdx].status << "\n";
                anyFound = true;
            } else {
                cout << "  No matching record.\n";
            }

            cout << "\n Total Citizen Requests\n";
            cout << "---------------------------------------------------------------------\n";
            int reqIdx = binarySearchById(requests, requestCount, targetId);
            if (reqIdx != -1) {
                cout << "  " << left << setw(8) << "ID" << setw(16) << "Citizen"
                     << setw(18) << "Issue" << setw(12) << "District"
                     << setw(10) << "Priority" << setw(12) << "Status" << "\n";
                cout << "  " << left << setw(8) << requests[reqIdx].id << setw(16) << requests[reqIdx].citizenName
                     << setw(18) << requests[reqIdx].issue << setw(12) << requests[reqIdx].district
                     << setw(10) << requests[reqIdx].priority << setw(12) << requests[reqIdx].status << "\n";
                anyFound = true;
            } else {
                cout << "  No matching record.\n";
            }
            cout << "=====================================================================\n";

            if (!anyFound) {
                cout << "[Info] ID " << targetId << " not found in any module.\n";
            }
        }
        else if (choice == 4) {
            string district = getValidDistrict("Enter District to search (D1 to D6): ");
            int matches = 0;

            cout << "\n=====================================================================\n";
            cout << " DISTRICT SEARCH REPORT: " << district << "\n";
            cout << "=====================================================================\n";

            cout << " Total Monitored Roads\n";
            cout << "---------------------------------------------------------------------\n";
            bool foundGroup = false;
            for (int i = 0; i < roadCount; i++) {
                if (roads[i].district == district) {
                    if (!foundGroup) {
                        cout << "  " << left << setw(8) << "ID" << setw(22) << "Name"
                             << setw(12) << "Traffic" << setw(15) << "Status" << "\n";
                    }
                    cout << "  " << left << setw(8) << roads[i].id << setw(22) << roads[i].name
                         << setw(12) << roads[i].congestionLevel << setw(15) << roads[i].status << "\n";
                    matches++;
                    foundGroup = true;
                }
            }
            if (!foundGroup) cout << "  No records found.\n";

            cout << "\n Total Public Facilities\n";
            cout << "---------------------------------------------------------------------\n";
            foundGroup = false;
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i].district == district) {
                    if (!foundGroup) {
                        cout << "  " << left << setw(8) << "ID" << setw(22) << "Name"
                             << setw(14) << "Type" << setw(8) << "Cap" << setw(12) << "Status" << "\n";
                    }
                    cout << "  " << left << setw(8) << facilities[i].id << setw(22) << facilities[i].name
                         << setw(14) << facilities[i].type << setw(8) << facilities[i].capacity
                         << setw(12) << facilities[i].status << "\n";
                    matches++;
                    foundGroup = true;
                }
            }
            if (!foundGroup) cout << "  No records found.\n";

            cout << "\n Total Emergency Units\n";
            cout << "---------------------------------------------------------------------\n";
            foundGroup = false;
            for (int i = 0; i < unitCount; i++) {
                if (units[i].district == district) {
                    if (!foundGroup) {
                        cout << "  " << left << setw(8) << "ID" << setw(20) << "Unit Type"
                             << setw(15) << "Status" << setw(20) << "Mission" << "\n";
                    }
                    cout << "  " << left << setw(8) << units[i].id << setw(20) << units[i].unitType
                         << setw(15) << units[i].status << setw(20) << units[i].mission << "\n";
                    matches++;
                    foundGroup = true;
                }
            }
            if (!foundGroup) cout << "  No records found.\n";

            cout << "\n Total Utility Networks\n";
            cout << "---------------------------------------------------------------------\n";
            foundGroup = false;
            for (int i = 0; i < utilityCount; i++) {
                if (utilities[i].district == district) {
                    if (!foundGroup) {
                        cout << "  " << left << setw(8) << "ID" << setw(16) << "Type"
                             << setw(10) << "Usage%" << setw(16) << "Status" << "\n";
                    }
                    cout << "  " << left << setw(8) << utilities[i].id << setw(16) << utilities[i].utilityType
                         << setw(10) << utilities[i].usagePercent << setw(16) << utilities[i].status << "\n";
                    matches++;
                    foundGroup = true;
                }
            }
            if (!foundGroup) cout << "  No records found.\n";

            cout << "\n Total Citizen Requests\n";
            cout << "---------------------------------------------------------------------\n";
            foundGroup = false;
            for (int i = 0; i < requestCount; i++) {
                if (requests[i].district == district) {
                    if (!foundGroup) {
                        cout << "  " << left << setw(8) << "ID" << setw(18) << "Citizen"
                             << setw(22) << "Issue" << setw(10) << "Priority" << setw(12) << "Status" << "\n";
                    }
                    cout << "  " << left << setw(8) << requests[i].id << setw(18) << requests[i].citizenName
                         << setw(22) << requests[i].issue << setw(10) << requests[i].priority
                         << setw(12) << requests[i].status << "\n";
                    matches++;
                    foundGroup = true;
                }
            }
            if (!foundGroup) cout << "  No records found.\n";

            cout << "=====================================================================\n";
            cout << " Total Matches Found in " << district << ": " << matches << "\n";
            cout << "=====================================================================\n";
        }
    } while (choice != 0);
}

// SYSTEM INFORMATION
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
    cout << "Language       : C++\n";
    cout << "Data Structures: Structs, Pointers, Dynamic Arrays, 6x4 2D Matrix\n";
    cout << "Algorithms     : Linear Search, Binary Search, Bubble & Selection Sort\n\n";
    cout << "--- Dynamic Heap Memory Allocation Status ---\n";
    cout << "Roads          : " << roadCount << " / " << roadCap << " slots used\n";
    cout << "Facilities     : " << facilityCount << " / " << facilityCap << " slots used\n";
    cout << "Emergency Units: " << unitCount << " / " << unitCap << " slots used\n";
    cout << "Utilities      : " << utilityCount << " / " << utilityCap << " slots used\n";
    cout << "Requests       : " << requestCount << " / " << requestCap << " slots used\n";
}
