#include "algorithms.h"
#include "roads.h"

#include <climits>
#include <iostream>

namespace civicore {
int linearSearchRoad(const Road roads[], int count, int id) {
    // Linear search works without sorting: inspect each array element in order.
    for (int i = 0; i < count; ++i) {
        if (roads[i].id == id) return i;
    }
    return -1;
}

int binarySearchRoad(const Road roads[], int count, int id) {
    int left = 0;
    int right = count - 1;
    while (left <= right) {
        const int middle = left + (right - left) / 2;
        if (roads[middle].id == id) return middle;
        if (roads[middle].id < id) left = middle + 1;
        else right = middle - 1;
    }
    return -1;
}

void searchSortMenu(CityData& city) {
    while (true) {
        printHeading("SEARCH & SORT CENTER");
        std::cout << "[1] Linear Search\n[2] Binary Search\n[3] Sort Roads by ID\n"
                  << "[4] Sort Roads by Name\n[5] Sort Roads by Traffic Level\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 5);
        if (choice == 0) return;
        if (city.roadCount == 0) {
            std::cout << "No road records available.\n";
            continue;
        }
        if (choice == 1 || choice == 2) {
            const int id = readInt("Road ID to search: ", 1, INT_MAX);
            if (choice == 1) {
                std::cout << "Linear Search examines unsorted records one by one: O(n).\n";
                const int index = linearSearchRoad(city.roads, city.roadCount, id);
                if (index == -1) std::cout << "Road not found.\n";
                else printRoad(city.roads[index]);
            } else {
                // Binary search requires ID ordering. Sort a copy so a previous
                // name/traffic sort cannot break the precondition or reorder live records.
                Road sortedRoads[MAX_RECORDS];
                for (int i = 0; i < city.roadCount; ++i) sortedRoads[i] = city.roads[i];
                bubbleSortRoads(sortedRoads, city.roadCount, RoadSortField::Id);
                std::cout << "Binary Search uses a copy sorted by Road ID.\n"
                          << "Search: O(log n); Bubble Sort preparation: O(n^2).\n";
                const int index = binarySearchRoad(sortedRoads, city.roadCount, id);
                if (index == -1) std::cout << "Road not found.\n";
                else printRoad(sortedRoads[index]);
            }
        } else {
            const RoadSortField field = choice == 3 ? RoadSortField::Id :
                (choice == 4 ? RoadSortField::Name : RoadSortField::TrafficLevel);
            bubbleSortRoads(city.roads, city.roadCount, field);
            std::cout << "Roads sorted successfully in ascending order using Bubble Sort.\n";
            if (choice == 5) std::cout << "Traffic order: Low, Moderate, High.\n";
            printRoads(city.roads, city.roadCount);
        }
    }
}
} // namespace civicore
