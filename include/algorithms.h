#ifndef CIVICORE_ALGORITHMS_H
#define CIVICORE_ALGORITHMS_H
#include "common.h"
namespace civicore {
enum class RoadSortField { Id, Name, TrafficLevel };
int linearSearchRoad(const Road roads[], int count, int id);
// Caller must supply records sorted by ascending ID.
int binarySearchRoad(const Road roads[], int count, int id);
void bubbleSortRoads(Road roads[], int count, RoadSortField field);
void searchSortMenu(CityData& city);
void roadSortMenu(CityData& city);
}
#endif
