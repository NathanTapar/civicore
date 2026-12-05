#include "common.h"
#include "algorithms.h"
#include "emergency.h"
#include "facilities.h"
#include "requests.h"
#include "roads.h"
#include "statistics.h"
#include "utilities.h"

#include <iostream>
#include <new>

namespace civicore {
namespace {
void systemInformation() {
    printHeading("SYSTEM INFORMATION");
    std::cout
        << "Project Name: CiviCore: Smart City Infrastructure Management System\n"
        << "Description: Manage city infrastructure and citizen service requests.\n"
        << "Programming Language: C++17 (standard libraries only)\n"
        << "Data Structures: Structures, fixed record arrays, pointers, dynamic arrays,\n"
        << "                 and a two-dimensional connectivity matrix.\n"
        << "Searching Algorithms: Manual Linear Search and Binary Search by Road ID.\n"
        << "Sorting Algorithm: Manual Bubble Sort by Road ID, Name, or Traffic Level.\n"
        << "Modules: Roads; Public Facilities; Emergency Services; Utilities;\n"
        << "         Citizen Requests; City Statistics; Search & Sort; System Information.\n"
        << "Project Purpose: C++ Data Structures Final Project / Milestone 3.\n"
        << "Capacity: 100 records per management module. IDs are positive integers.\n"
        << "Storage: In-memory for the current session; records start empty.\n"
        << "Text fields: Up to 80 bytes; long table cells are shortened.\n"
        << "Use module Search to read the complete fields of a record.\n";
}

void dashboard(CityData& city) {
    while (true) {
        printHeading("                  CIVICORE\n       SMART CITY INFRASTRUCTURE SYSTEM");
        std::cout << "[1] Road & Transportation Management\n"
                  << "[2] Public Facility Management\n"
                  << "[3] Emergency Service Management\n"
                  << "[4] Utility Monitoring\n"
                  << "[5] Citizen Service Requests\n"
                  << "[6] City Statistics\n"
                  << "[7] Search & Sort Center\n"
                  << "[8] System Information\n\n[0] Exit\n";
        switch (readInt("Enter your choice: ", 0, 8)) {
        case 1: roadsMenu(city); break;
        case 2: facilitiesMenu(city); break;
        case 3: emergencyMenu(city); break;
        case 4: utilitiesMenu(city); break;
        case 5: requestsMenu(city); break;
        case 6: statisticsMenu(city); break;
        case 7: searchSortMenu(city); break;
        case 8: systemInformation(); break;
        case 0:
            std::cout << "Exiting CiviCore. Session records have been cleared. Goodbye!\n";
            return;
        }
    }
}
} // namespace
} // namespace civicore

int main() {
    try {
        civicore::CityData city;
        civicore::dashboard(city);
    } catch (const civicore::InputClosed&) {
        std::cout << "\nInput closed. Exiting CiviCore safely.\n";
    } catch (const std::bad_alloc&) {
        std::cerr << "Insufficient memory. CiviCore is closing safely.\n";
        return 1;
    }
    return 0;
}
