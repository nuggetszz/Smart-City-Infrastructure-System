#pragma once
#include "structures.h"

// Input Validation
int getValidInt(const string &prompt);
int getValidIntInRange(const string &prompt, int minVal, int maxVal);
string getValidDistrict(const string &prompt);

// Road & Transportation
void manageRoads(Road* &roads, int &count, int &capacity);

// Public Facilities
void manageFacilities(Facility* &facilities, int &count, int &capacity);

// Emergency Services
void manageEmergencies(EmergencyUnit* &units, int &count, int &capacity);

// Utility Monitoring
void manageUtilities(Utility* &utilities, int &count, int &capacity);

// Requests
void manageRequests(Request* &requests, int &count, int &capacity);

// City Statistics & Matrix
void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facilityCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilityCount,
    const Request requests[], int requestCount,
    int cityGrid[GRID_ROWS][GRID_COLUMNS]
);

// Search and Sort Records
void searchAndSortMenu(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    Request requests[], int requestCount
);

// System Information
void showSystemInfo(
    int roadCount, int roadCap,
    int facilityCount, int facilityCap,
    int unitCount, int unitCap,
    int utilityCount, int utilityCap,
    int requestCount, int requestCap
);
