#include "facilities.h"

#include <climits>
#include <iostream>

namespace civicore {
namespace {

int findFacility(const CityData& city, int id) {
    for (int i = 0; i < city.facilityCount; ++i) {
        if (city.facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void readFacilityFields(Facility& facility) {
    facility.name = readText("Facility name: ");
    facility.type = readChoice("Facility type", FACILITY_TYPES, 5);
    facility.location = readText("Location: ");
    facility.capacity = readInt("Capacity: ", 0, INT_MAX);
    facility.status = readChoice("Facility status", FACILITY_STATUSES, 3);
}

void printFacility(const Facility& facility) {
    std::cout << "ID: " << facility.id
              << "\nName: " << facility.name
              << "\nType: " << FACILITY_TYPES[facility.type - 1]
              << "\nLocation: " << facility.location
              << "\nCapacity: " << facility.capacity
              << "\nStatus: " << FACILITY_STATUSES[facility.status - 1] << '\n';
}

void addFacility(CityData& city) {
    if (city.facilityCount == MAX_RECORDS) {
        std::cout << "Facility records are full.\n";
        return;
    }
    Facility facility;
    facility.id = readInt("Facility ID: ", 1, INT_MAX);
    if (findFacility(city, facility.id) != -1) {
        std::cout << "A facility with that ID already exists.\n";
        return;
    }
    readFacilityFields(facility);
    city.facilities[city.facilityCount] = facility;
    ++city.facilityCount;
    std::cout << "Facility added successfully.\n";
}

void viewFacilities(const CityData& city) {
    if (city.facilityCount == 0) {
        std::cout << "No facility records.\n";
        return;
    }
    printHeading("Facility Records");
    printTableRow({"ID", "Name", "Type", "Location", "Capacity", "Status"},
                  {10, 20, 16, 20, 10, 16});
    for (int i = 0; i < city.facilityCount; ++i) {
        const Facility& facility = city.facilities[i];
        printTableRow({std::to_string(facility.id), facility.name,
                       FACILITY_TYPES[facility.type - 1], facility.location,
                       std::to_string(facility.capacity),
                       FACILITY_STATUSES[facility.status - 1]},
                      {10, 20, 16, 20, 10, 16});
    }
    std::cout << "Use Search for full record details.\n";
}

void updateFacility(CityData& city) {
    if (city.facilityCount == 0) {
        std::cout << "No facility records.\n";
        return;
    }
    const int id = readInt("Facility ID to update: ", 1, INT_MAX);
    const int index = findFacility(city, id);
    if (index == -1) {
        std::cout << "Facility not found.\n";
        return;
    }
    Facility replacement;
    replacement.id = id;
    readFacilityFields(replacement);
    city.facilities[index] = replacement;
    std::cout << "Facility updated successfully.\n";
}

void deleteFacility(CityData& city) {
    if (city.facilityCount == 0) {
        std::cout << "No facility records.\n";
        return;
    }
    const int id = readInt("Facility ID to delete: ", 1, INT_MAX);
    const int index = findFacility(city, id);
    if (index == -1) {
        std::cout << "Facility not found.\n";
        return;
    }
    for (int i = index; i < city.facilityCount - 1; ++i) {
        city.facilities[i] = city.facilities[i + 1];
    }
    city.facilities[city.facilityCount - 1] = Facility{};
    --city.facilityCount;
    std::cout << "Facility deleted successfully.\n";
}

void searchFacility(const CityData& city) {
    if (city.facilityCount == 0) {
        std::cout << "No facility records.\n";
        return;
    }
    const int id = readInt("Facility ID to search: ", 1, INT_MAX);
    const int index = findFacility(city, id);
    if (index == -1) {
        std::cout << "Facility not found.\n";
        return;
    }
    printHeading("Facility Details");
    printFacility(city.facilities[index]);
}

} // namespace

void facilitiesMenu(CityData& city) {
    while (true) {
        printHeading("PUBLIC FACILITIES MANAGEMENT");
        std::cout << "[1] Add Facility\n[2] View Facilities\n[3] Update Facility\n"
                  << "[4] Delete Facility\n[5] Search Facility\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 5);
        switch (choice) {
            case 1: addFacility(city); break;
            case 2: viewFacilities(city); break;
            case 3: updateFacility(city); break;
            case 4: deleteFacility(city); break;
            case 5: searchFacility(city); break;
            case 0: return;
        }
    }
}

} // namespace civicore
