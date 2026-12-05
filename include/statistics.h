#ifndef CIVICORE_STATISTICS_H
#define CIVICORE_STATISTICS_H
#include "common.h"
namespace civicore {
struct CityStatistics {
    int totalRoads = 0;
    int highTrafficRoads = 0;
    int publicFacilities = 0;
    int emergencyUnits = 0;
    int availableEmergencyUnits = 0;
    int totalUtilities = 0;
    int operationalUtilities = 0;
    int totalRequests = 0;
    int pendingRequests = 0;
    int inProgressRequests = 0;
    int resolvedRequests = 0;
};
CityStatistics calculateStatistics(const CityData& city);
void printStatistics(const CityStatistics& stats);
void trafficMemoryReport(const CityData& city);
void statisticsMenu(CityData& city);
}
#endif
