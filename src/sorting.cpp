#include "algorithms.h"
#include "roads.h"

#include <iostream>

namespace civicore {
namespace {
bool outOfOrder(const Road& left, const Road& right, RoadSortField field) {
    if (field == RoadSortField::Name) return left.name > right.name;
    if (field == RoadSortField::TrafficLevel) {
        return left.trafficLevel > right.trafficLevel;
    }
    return left.id > right.id;
}
} // namespace

void bubbleSortRoads(Road roads[], int count, RoadSortField field) {
    // Compare neighboring records and move the largest remaining key to the end.
    for (int pass = 0; pass < count - 1; ++pass) {
        bool swapped = false;
        for (int i = 0; i < count - 1 - pass; ++i) {
            if (outOfOrder(roads[i], roads[i + 1], field)) {
                Road temporary = roads[i];
                roads[i] = roads[i + 1];
                roads[i + 1] = temporary;
                swapped = true;
            }
        }
        // Equal keys are never swapped, so the sort is stable.
        if (!swapped) break;
    }
}

void roadSortMenu(CityData& city) {
    while (true) {
        printHeading("SORT ROADS");
        std::cout << "[1] Sort Roads by ID\n[2] Sort Roads by Name\n"
                  << "[3] Sort Roads by Traffic Level\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 3);
        if (choice == 0) return;
        if (city.roadCount == 0) {
            std::cout << "No road records available.\n";
            continue;
        }
        const RoadSortField field = choice == 1 ? RoadSortField::Id :
            (choice == 2 ? RoadSortField::Name : RoadSortField::TrafficLevel);
        bubbleSortRoads(city.roads, city.roadCount, field);
        std::cout << "Roads sorted successfully in ascending order using Bubble Sort.\n";
        if (choice == 3) std::cout << "Traffic order: Low, Moderate, High.\n";
        printRoads(city.roads, city.roadCount);
    }
}
} // namespace civicore
