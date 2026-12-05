#include "matrix.h"

#include <iomanip>
#include <iostream>

namespace civicore {
namespace {
const char* const DISTRICTS[DISTRICT_COUNT] = {
    "A - Central", "B - North", "C - East", "D - South"};

void printConnectionCounts(const int matrix[][DISTRICT_COUNT]) {
    for (int district = 0; district < DISTRICT_COUNT; ++district) {
        std::cout << "District " << DISTRICTS[district] << ": "
                  << countDistrictConnections(matrix, district) << " connection(s)\n";
    }
    std::cout << "Total unique road links: " << countRoadLinks(matrix) << '\n';
}
} // namespace

int countDistrictConnections(const int matrix[][DISTRICT_COUNT], int district) {
    int count = 0;
    for (int column = 0; column < DISTRICT_COUNT; ++column) {
        if (matrix[district][column] == 1) ++count;
    }
    return count;
}

int countRoadLinks(const int matrix[][DISTRICT_COUNT]) {
    int links = 0;
    // Only the upper triangle is counted: A-B and B-A describe the same road link.
    for (int row = 0; row < DISTRICT_COUNT; ++row) {
        for (int column = row + 1; column < DISTRICT_COUNT; ++column) {
            if (matrix[row][column] == 1) ++links;
        }
    }
    return links;
}

void printConnectivityMatrix(const int matrix[][DISTRICT_COUNT]) {
    printHeading("CITY ROAD CONNECTIVITY MATRIX");
    for (int i = 0; i < DISTRICT_COUNT; ++i) {
        std::cout << '[' << i + 1 << "] " << DISTRICTS[i] << '\n';
    }
    std::cout << "\n     A   B   C   D\n";
    for (int row = 0; row < DISTRICT_COUNT; ++row) {
        std::cout << ' ' << static_cast<char>('A' + row) << "  ";
        for (int column = 0; column < DISTRICT_COUNT; ++column) {
            std::cout << std::setw(4) << matrix[row][column];
        }
        std::cout << '\n';
    }
    std::cout << "Rows and columns represent the four districts.\n"
              << "1 = direct connection; 0 = no direct connection.\n"
              << "Links are two-way; diagonal values are zero (no self-links).\n";
}

void matrixMenu(CityData& city) {
    while (true) {
        printConnectivityMatrix(city.connectivity);
        std::cout << "[1] Set District Connection\n[2] Count Connections\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 2) {
            printConnectionCounts(city.connectivity);
        } else {
            const int from = readInt("First district (1-4): ", 1, DISTRICT_COUNT) - 1;
            const int to = readInt("Second district (1-4): ", 1, DISTRICT_COUNT) - 1;
            if (from == to) {
                std::cout << "A district cannot connect to itself. Choose two different districts.\n";
                continue;
            }
            const int connected = readInt("Connection (0 = absent, 1 = present): ", 0, 1);
            city.connectivity[from][to] = connected;
            city.connectivity[to][from] = connected;
            std::cout << "Connection updated successfully in both directions.\n";
        }
    }
}
} // namespace civicore
