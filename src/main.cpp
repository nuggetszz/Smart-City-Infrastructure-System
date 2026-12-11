#include <iostream>
#include "structures.h"
#include "modules.h"

using namespace std;

int main() {
    // Dynamic array capacities and initial zero counts (no preloaded data)
    int roadCapacity = 5, roadCount = 0;
    int facilityCapacity = 5, facilityCount = 0;
    int unitCapacity = 5, unitCount = 0;
    int utilityCapacity = 5, utilityCount = 0;
    int requestCapacity = 5, requestCount = 0;

    // Allocate dynamic arrays on the heap
    Road* roads = new Road[roadCapacity];
    Facility* facilities = new Facility[facilityCapacity];
    EmergencyUnit* units = new EmergencyUnit[unitCapacity];
    Utility* utilities = new Utility[utilityCapacity];
    Request* requests = new Request[requestCapacity];

    // 2D Matrix for city districts and sectors
    int cityGrid[GRID_ROWS][GRID_COLS] = {0};

    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "   SMART CITY INFRASTRUCTURE SYSTEM\n";
        cout << "=========================================\n";
        cout << "[1] Road & Transportation Management\n";
        cout << "[2] Public Facility Management\n";
        cout << "[3] Emergency Service Management\n";
        cout << "[4] Utility Monitoring\n";
        cout << "[5] Citizen Service Requests\n";
        cout << "[6] City Statistics\n";
        cout << "[7] Search and Sort Records\n";
        cout << "[8] System Information\n";
        cout << "[0] Exit\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1:
                manageRoads(roads, roadCount, roadCapacity);
                break;
            case 2:
                manageFacilities(facilities, facilityCount, facilityCapacity);
                break;
            case 3:
                manageEmergencies(units, unitCount, unitCapacity);
                break;
            case 4:
                manageUtilities(utilities, utilityCount, utilityCapacity);
                break;
            case 5:
                manageRequests(requests, requestCount, requestCapacity);
                break;
            case 6:
                showCityStatistics(
                    roads, roadCount,
                    facilities, facilityCount,
                    units, unitCount,
                    utilities, utilityCount,
                    requests, requestCount,
                    cityGrid
                );
                break;
            case 7:
                searchAndSortMenu(
                    roads, roadCount,
                    facilities, facilityCount,
                    units, unitCount,
                    utilities, utilityCount,
                    requests, requestCount
                );
                break;
            case 8:
                showSystemInfo(
                    roadCount, roadCapacity,
                    facilityCount, facilityCapacity,
                    unitCount, unitCapacity,
                    utilityCount, utilityCapacity,
                    requestCount, requestCapacity
                );
                break;
            case 0:
                cout << "Freeing dynamic memory and exiting system...\n";
                break;
            default:
                cout << "[Error] Invalid option. Please choose between 0 and 8.\n";
        }
    } while (choice != 0);

    // Free dynamically allocated heap memory and reset pointers to nullptr
    delete[] roads;
    roads = nullptr;

    delete[] facilities;
    facilities = nullptr;

    delete[] units;
    units = nullptr;

    delete[] utilities;
    utilities = nullptr;

    delete[] requests;
    requests = nullptr;

    return 0;
}
