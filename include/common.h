#ifndef CIVICORE_COMMON_H
#define CIVICORE_COMMON_H

#include <initializer_list>
#include <stdexcept>
#include <string>

namespace civicore {
constexpr int MAX_RECORDS = 100;
constexpr int MAX_TEXT_LENGTH = 80;
constexpr int DISTRICT_COUNT = 4;

struct Road {
    int id = 0;
    std::string name;
    std::string location;
    int trafficLevel = 1;
    int condition = 1;
};
struct Facility {
    int id = 0;
    std::string name;
    int type = 1;
    std::string location;
    int capacity = 0;
    int status = 1;
};
struct EmergencyUnit {
    int id = 0;
    int type = 1;
    std::string location;
    int availability = 1;
    int responseStatus = 1;
};
struct Utility {
    int id = 0;
    int type = 1;
    std::string area;
    int status = 1;
    int usageLevel = 1;
};
struct ServiceRequest {
    int id = 0;
    std::string requester;
    int category = 1;
    std::string location;
    int priority = 1;
    int status = 1;
};

struct CityData {
    Road roads[MAX_RECORDS];
    int roadCount = 0;
    Facility facilities[MAX_RECORDS];
    int facilityCount = 0;
    EmergencyUnit emergencyUnits[MAX_RECORDS];
    int emergencyCount = 0;
    Utility utilities[MAX_RECORDS];
    int utilityCount = 0;
    ServiceRequest requests[MAX_RECORDS];
    int requestCount = 0;
    int connectivity[DISTRICT_COUNT][DISTRICT_COUNT] = {
        {0, 1, 1, 0}, {1, 0, 1, 1}, {1, 1, 0, 1}, {0, 1, 1, 0}
    };
};

class InputClosed : public std::runtime_error {
public:
    InputClosed() : std::runtime_error("Input stream closed") {}
};

int readInt(const std::string& prompt, int minimum, int maximum);
std::string readText(const std::string& prompt);
int readChoice(const std::string& label, const char* const options[], int count);
void printHeading(const std::string& title);
void printTableRow(std::initializer_list<std::string> cells,
                   std::initializer_list<int> widths);

extern const char* const TRAFFIC_LEVELS[3];
extern const char* const ROAD_CONDITIONS[4];
extern const char* const FACILITY_TYPES[5];
extern const char* const FACILITY_STATUSES[3];
extern const char* const UNIT_TYPES[4];
extern const char* const AVAILABILITIES[2];
extern const char* const RESPONSE_STATUSES[3];
extern const char* const UTILITY_TYPES[4];
extern const char* const UTILITY_STATUSES[3];
extern const char* const USAGE_LEVELS[4];
extern const char* const REQUEST_CATEGORIES[5];
extern const char* const PRIORITIES[4];
extern const char* const REQUEST_STATUSES[3];
} // namespace civicore
#endif
