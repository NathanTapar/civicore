#ifndef CIVICORE_MATRIX_H
#define CIVICORE_MATRIX_H
#include "common.h"
namespace civicore {
int countDistrictConnections(const int matrix[][DISTRICT_COUNT], int district);
int countRoadLinks(const int matrix[][DISTRICT_COUNT]);
void printConnectivityMatrix(const int matrix[][DISTRICT_COUNT]);
void matrixMenu(CityData& city);
}
#endif
