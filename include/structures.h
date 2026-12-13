#pragma once
#include <string>
using namespace std;

const int GRID_ROWS = 6;    // D1 to D6
const int GRID_COLUMNS = 4; // Roads, Facilities, Units, Requests

struct Road {
    int id;
    string name;
    string district;     // "D1" to "D6"
    int congestionLevel; // 1 to 10
    string status;       // "Open", "Maintenance", "Closed"
};

struct Facility {
    int id;
    string name;
    string type;         // Hospital, School, Park, etc.
    string district;     // "D1" to "D6"
    int capacity;
    string status;       // "Open", "Full", "Closed"
};

struct EmergencyUnit {
    int id;
    string unitType;     // "Ambulance", "Fire Truck", "Police Patrol"
    string district;     // "D1" to "D6"
    string status;       // "Available", "Dispatched"
    string mission;
};

struct Utility {
    int id;
    string utilityType;  // "Water", "Electricity", "Waste"
    string district;     // "D1" to "D6"
    string status;       // "Normal", "Warning", "Critical"
    int usagePercent;    // 0 to 100
};

struct Request {
    int id;
    string citizenName;
    string issue;
    string district;     // "D1" to "D6"
    string priority;     // "Low", "Medium", "High"
    string status;       // "Pending", "In Progress", "Done"
};
