#include <iostream>
#include "structures.h"
#include "modules.h"

using namespace std;

int main() {
    Road roads[MAX_RECORDS];
    int roadCount = 0;

    Facility facilities[MAX_RECORDS];
    int facilityCount = 0;

    EmergencyUnit units[MAX_RECORDS];
    int unitCount = 0;

    Utility utilities[MAX_RECORDS];
    int utilityCount = 0;

    Request requests[MAX_RECORDS];
    int requestCount = 0;

    // Pre-load sample city records so the demo works right away
    loadInitialData(roads, roadCount, facilities, facilityCount,
                    units, unitCount, utilities, utilityCount,
                    requests, requestCount);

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

        choice = getValidInt("\nEnter your choice: ", 0, 8);

        switch (choice) {
            case 1: roadMenu(roads, roadCount); break;
            case 2: facilityMenu(facilities, facilityCount); break;
            case 3: emergencyMenu(units, unitCount); break;
            case 4: utilityMenu(utilities, utilityCount); break;
            case 5: requestMenu(requests, requestCount); break;
            case 6: showCityStatistics(roads, roadCount, facilities, facilityCount,
                                       units, unitCount, requests, requestCount); break;
            case 7: searchAndSortMenu(roads, roadCount); break;
            case 8: showSystemInfo(); break;
            case 0: cout << "Exiting Smart City Infrastructure System. Goodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}