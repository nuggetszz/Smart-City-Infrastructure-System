#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
using namespace std;

const int GRID_ROWS = 4;
const int GRID_COLS = 4;

struct Road {
    int id;
    string name;
    string district;
    int congestionLevel; // 1 to 10
    string status;       // "Good", "Under Repair", "Closed"
};

struct Facility {
    int id;
    string name;
    string type;         // "Hospital", "School", "Park", etc.
    string district;
    int capacity;
    string status;       // "Open", "Full", "Closed"
};

struct EmergencyUnit {
    int id;
    string unitType;     // "Ambulance", "Fire Truck", "Police Patrol"
    string district;
    string status;       // "Available", "Dispatched"
    string mission;
};

struct Utility {
    int id;
    string utilityType;  // "Water", "Electricity", "Waste"
    string district;
    string status;       // "Normal", "Warning", "Critical"
    int usagePercent;
};

struct Request {
    int id;
    string citizenName;
    string issue;
    string district;
    string priority;     // "Low", "Medium", "High"
    string status;       // "Pending", "In Progress", "Resolved"
};

#endif
