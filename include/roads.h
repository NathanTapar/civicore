#ifndef CIVICORE_ROADS_H
#define CIVICORE_ROADS_H
#include "common.h"
namespace civicore {
void roadsMenu(CityData& city);
void printRoads(const Road roads[], int count);
void printRoad(const Road& road);
}
#endif
