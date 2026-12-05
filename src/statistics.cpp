#include "statistics.h"
#include "matrix.h"

#include <iostream>
#include <new>

namespace civicore {
CityStatistics calculateStatistics(const CityData& city) {
    CityStatistics stats;
    // Traverse the actual arrays rather than relying on example totals.
    for (int i = 0; i < city.roadCount; ++i) {
        ++stats.totalRoads;
        if (city.roads[i].trafficLevel == 3) ++stats.highTrafficRoads;
    }
    for (int i = 0; i < city.facilityCount; ++i) ++stats.publicFacilities;
    for (int i = 0; i < city.emergencyCount; ++i) {
        ++stats.emergencyUnits;
        if (city.emergencyUnits[i].availability == 1) ++stats.availableEmergencyUnits;
    }
    for (int i = 0; i < city.utilityCount; ++i) {
        ++stats.totalUtilities;
        if (city.utilities[i].status == 1) ++stats.operationalUtilities;
    }
    for (int i = 0; i < city.requestCount; ++i) {
        ++stats.totalRequests;
        if (city.requests[i].status == 1) ++stats.pendingRequests;
        else if (city.requests[i].status == 2) ++stats.inProgressRequests;
        else if (city.requests[i].status == 3) ++stats.resolvedRequests;
    }
    return stats;
}

void printStatistics(const CityStatistics& stats) {
    printHeading("CITY STATISTICS");
    std::cout << "Total Roads: " << stats.totalRoads
              << "\nHigh Traffic Roads: " << stats.highTrafficRoads
              << "\nPublic Facilities: " << stats.publicFacilities
              << "\nEmergency Units: " << stats.emergencyUnits
              << "\nAvailable Emergency Units: " << stats.availableEmergencyUnits
              << "\nTotal Utilities: " << stats.totalUtilities
              << "\nOperational Utilities: " << stats.operationalUtilities
              << "\nTotal Citizen Requests: " << stats.totalRequests
              << "\nPending Requests: " << stats.pendingRequests
              << "\nIn Progress Requests: " << stats.inProgressRequests
              << "\nResolved Requests: " << stats.resolvedRequests << '\n';
}

void trafficMemoryReport(const CityData& city) {
    printHeading("DYNAMIC TRAFFIC MEMORY REPORT");
    if (city.roadCount == 0) {
        std::cout << "No road records available. Nothing to allocate.\n";
        return;
    }
    // Runtime road count determines the size; the temporary report owns this buffer.
    int* trafficData = new (std::nothrow) int[city.roadCount];
    if (trafficData == nullptr) {
        std::cout << "Unable to allocate memory for the traffic report.\n";
        return;
    }
    for (int i = 0; i < city.roadCount; ++i) trafficData[i] = city.roads[i].trafficLevel;

    std::cout << "Allocated " << city.roadCount << " traffic scores using new[].\n"
              << "Pointer variable address (&trafficData): " << &trafficData << '\n'
              << "Allocated array address (trafficData): " << static_cast<void*>(trafficData) << '\n'
              << "Dereferenced first score (*trafficData): " << *trafficData << '\n'
              << "Scores: 1 = Low, 2 = Moderate, 3 = High.\n";
    int highTraffic = 0;
    for (int i = 0; i < city.roadCount; ++i) {
        const int* score = trafficData + i;
        if (*score == 3) ++highTraffic;
        std::cout << "Road ID " << city.roads[i].id << ": score " << *score
                  << " at " << static_cast<const void*>(score) << '\n';
    }
    std::cout << "High Traffic Roads: " << highTraffic << '\n';
    // No input or early return between allocation and release. Each new[] has
    // a matching delete[]; nullptr prevents accidental reuse of the freed address.
    delete[] trafficData;
    trafficData = nullptr;
    std::cout << "Memory released with delete[]. Pointer reset to nullptr: "
              << (trafficData == nullptr ? "yes" : "no") << '\n';
}

void statisticsMenu(CityData& city) {
    while (true) {
        printStatistics(calculateStatistics(city));
        std::cout << "[1] City Road Connectivity Matrix\n"
                  << "[2] Dynamic Traffic Memory Report\n[0] Back\n";
        switch (readInt("Enter your choice: ", 0, 2)) {
        case 1: matrixMenu(city); break;
        case 2: trafficMemoryReport(city); break;
        case 0: return;
        }
    }
}
} // namespace civicore
