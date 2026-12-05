#include "roads.h"
#include "algorithms.h"

#include <climits>
#include <iostream>

namespace civicore {
namespace {
Road readRoadFields(int id) {
    Road road;
    road.id = id;
    road.name = readText("Road name: ");
    road.location = readText("Location: ");
    road.trafficLevel = readChoice("Traffic level", TRAFFIC_LEVELS, 3);
    road.condition = readChoice("Road condition", ROAD_CONDITIONS, 4);
    return road;
}

bool roadsEmpty(const CityData& city) {
    if (city.roadCount == 0) {
        std::cout << "No road records available.\n";
        return true;
    }
    return false;
}

void addRoad(CityData& city) {
    if (city.roadCount == MAX_RECORDS) {
        std::cout << "Road array is full (100 records). Delete a road first.\n";
        return;
    }
    const int id = readInt("Road ID: ", 1, INT_MAX);
    if (linearSearchRoad(city.roads, city.roadCount, id) != -1) {
        std::cout << "Road ID already exists.\n";
        return;
    }
    const Road road = readRoadFields(id);
    city.roads[city.roadCount] = road;
    ++city.roadCount;
    std::cout << "Road added successfully.\n";
}

void updateRoad(CityData& city) {
    if (roadsEmpty(city)) return;
    const int id = readInt("Road ID to update: ", 1, INT_MAX);
    const int index = linearSearchRoad(city.roads, city.roadCount, id);
    if (index == -1) {
        std::cout << "Road not found.\n";
        return;
    }
    std::cout << "Enter replacement fields (Road ID stays the same).\n";
    const Road replacement = readRoadFields(id);
    city.roads[index] = replacement;
    std::cout << "Road updated successfully.\n";
}

void deleteRoad(CityData& city) {
    if (roadsEmpty(city)) return;
    const int id = readInt("Road ID to delete: ", 1, INT_MAX);
    const int index = linearSearchRoad(city.roads, city.roadCount, id);
    if (index == -1) {
        std::cout << "Road not found.\n";
        return;
    }
    // Keep the used part of the array contiguous after deletion.
    for (int i = index; i < city.roadCount - 1; ++i) {
        city.roads[i] = city.roads[i + 1];
    }
    --city.roadCount;
    city.roads[city.roadCount] = Road{};
    std::cout << "Road deleted successfully.\n";
}

void searchRoad(const CityData& city) {
    if (roadsEmpty(city)) return;
    const int id = readInt("Road ID to search: ", 1, INT_MAX);
    const int index = linearSearchRoad(city.roads, city.roadCount, id);
    if (index == -1) std::cout << "Road not found.\n";
    else printRoad(city.roads[index]);
}
} // namespace

void printRoad(const Road& road) {
    std::cout << "Road ID: " << road.id << "\nRoad Name: " << road.name
              << "\nLocation: " << road.location
              << "\nTraffic Level: " << TRAFFIC_LEVELS[road.trafficLevel - 1]
              << "\nRoad Condition: " << ROAD_CONDITIONS[road.condition - 1] << '\n';
}

void printRoads(const Road roads[], int count) {
    if (count == 0) {
        std::cout << "No road records available.\n";
        return;
    }
    printTableRow({"Road ID", "Road Name", "Location", "Traffic", "Condition"},
                  {10, 24, 24, 10, 18});
    for (int i = 0; i < count; ++i) {
        const Road& road = roads[i];
        printTableRow({std::to_string(road.id), road.name, road.location,
                       TRAFFIC_LEVELS[road.trafficLevel - 1],
                       ROAD_CONDITIONS[road.condition - 1]}, {10, 24, 24, 10, 18});
    }
    std::cout << "Records: " << count << " / " << MAX_RECORDS
              << ". Search by ID for full fields.\n";
}

void roadsMenu(CityData& city) {
    while (true) {
        printHeading("ROAD & TRANSPORTATION MANAGEMENT");
        std::cout << "[1] Add Road\n[2] View All Roads\n[3] Update Road\n"
                  << "[4] Delete Road\n[5] Search Road\n[6] Sort Roads\n[0] Back\n";
        switch (readInt("Enter your choice: ", 0, 6)) {
        case 1: addRoad(city); break;
        case 2: printRoads(city.roads, city.roadCount); break;
        case 3: updateRoad(city); break;
        case 4: deleteRoad(city); break;
        case 5: searchRoad(city); break;
        case 6: roadSortMenu(city); break;
        case 0: return;
        }
    }
}
} // namespace civicore
