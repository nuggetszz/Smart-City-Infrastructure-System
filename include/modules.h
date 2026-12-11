#ifndef MODULES_H
#define MODULES_H

#include "structures.h"

// Helper for safe integer input
int getValidInt(string prompt, int minVal, int maxVal);

// Sample Data Loader
void loadInitialData(
    Road roads[], int &roadCount,
    Facility facilities[], int &facilityCount,
    EmergencyUnit units[], int &unitCount,
    Utility utilities[], int &utilityCount,
    Request requests[], int &requestCount
);

// Module 1: Road & Transportation + Matrix + Dynamic Memory
void roadMenu(Road roads[], int &roadCount);
void displayRoadMatrix();
void simulateDynamicTraffic();

// Module 2: Public Facilities
void facilityMenu(Facility facilities[], int &facilityCount);

// Module 3: Emergency Services (Includes Pointer Demo)
void emergencyMenu(EmergencyUnit units[], int &unitCount);

// Module 4: Utility Monitoring
void utilityMenu(Utility utilities[], int &utilityCount);

// Module 5: Citizen Service Requests
void requestMenu(Request requests[], int &requestCount);

// Module 6: City Statistics
void showCityStatistics(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Request requests[], int requestCount
);

// Module 7: Search and Sort Center
void searchAndSortMenu(Road roads[], int roadCount);
int linearSearchRoadByID(Road roads[], int count, int targetID);
int binarySearchRoadByID(Road roads[], int count, int targetID);
void bubbleSortRoadsByID(Road roads[], int count);
void selectionSortRoadsByName(Road roads[], int count);
void insertionSortRoadsByCondition(Road roads[], int count);

// Module 8: System Information & Big-O Defense Guide
void showSystemInfo();

#endif