#ifndef MODULES_H
#define MODULES_H

#include "structures.h"

// Input Validation Helper
int getValidInt(const string &prompt);

// Module 1: Road & Transportation Management
void manageRoads(Road* &roads, int &count, int &capacity);

// Module 2: Public Facility Management
void manageFacilities(Facility* &facilities, int &count, int &capacity);

// Module 3: Emergency Service Management
void manageEmergencies(EmergencyUnit* &units, int &count, int &capacity);

// Module 4: Utility Monitoring
void manageUtilities(Utility* &utilities, int &count, int &capacity);

// Module 5: Citizen Service Requests
void manageRequests(Request* &requests, int &count, int &capacity);

// Module 6: City Statistics & 2D Zone Matrix
void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facilityCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilityCount,
    const Request requests[], int requestCount,
    int cityGrid[GRID_ROWS][GRID_COLS]
);

// Module 7: Search and Sort Records
void searchAndSortMenu(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    Request requests[], int requestCount
);

// Module 8: System Information
void showSystemInfo(
    int roadCount, int roadCap,
    int facilityCount, int facilityCap,
    int unitCount, int unitCap,
    int utilityCount, int utilityCap,
    int requestCount, int requestCap
);

#endif
