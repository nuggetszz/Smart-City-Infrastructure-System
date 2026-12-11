#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
using namespace std;

const int MAX_RECORDS = 50;

// Module 1: Road & Transportation
struct Road {
    int id;
    string name;
    string location;
    int trafficLevel; // 1 (Low) to 10 (Severe)
    string condition; // Good, Under Repair, Closed
};

// Module 2: Public Facility
struct Facility {
    int id;
    string name;
    string type;      // School, Hospital, Park, Evacuation Center
    string location;
    int capacity;
    string status;    // Open, Full, Closed
};

// Module 3: Emergency Service
struct EmergencyUnit {
    int id;
    string unitType;  // Ambulance, Fire Truck, Police Patrol
    string location;
    string availability; // Available, Dispatched
    string responseStatus;
};

// Module 4: Utility Monitoring
struct Utility {
    int id;
    string type;      // Water, Electricity, Waste
    string area;
    string status;    // Normal, Warning, Outage
    int usageLevel;   // Percentage 0-100
};

// Module 5: Citizen Service Requests
struct Request {
    int id;
    string citizenName;
    string category;
    string location;
    string priority;  // Low, Medium, High
    string status;    // Pending, In Progress, Resolved
};

#endif