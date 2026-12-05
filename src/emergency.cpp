#include "emergency.h"

#include <climits>
#include <iostream>

namespace civicore {
namespace {

int findEmergencyUnit(const CityData& city, int id) {
    for (int i = 0; i < city.emergencyCount; ++i) {
        if (city.emergencyUnits[i].id == id) {
            return i;
        }
    }
    return -1;
}

void readEmergencyFields(EmergencyUnit& unit) {
    unit.type = readChoice("Unit type", UNIT_TYPES, 4);
    unit.location = readText("Location: ");
    unit.availability = readChoice("Availability", AVAILABILITIES, 2);
    unit.responseStatus = readChoice("Response status", RESPONSE_STATUSES, 3);
}

void printEmergencyUnit(const EmergencyUnit& unit) {
    std::cout << "ID: " << unit.id
              << "\nType: " << UNIT_TYPES[unit.type - 1]
              << "\nLocation: " << unit.location
              << "\nAvailability: " << AVAILABILITIES[unit.availability - 1]
              << "\nResponse status: " << RESPONSE_STATUSES[unit.responseStatus - 1]
              << '\n';
}

void addEmergencyUnit(CityData& city) {
    if (city.emergencyCount == MAX_RECORDS) {
        std::cout << "Emergency unit records are full.\n";
        return;
    }
    EmergencyUnit unit;
    unit.id = readInt("Emergency unit ID: ", 1, INT_MAX);
    if (findEmergencyUnit(city, unit.id) != -1) {
        std::cout << "An emergency unit with that ID already exists.\n";
        return;
    }
    readEmergencyFields(unit);
    city.emergencyUnits[city.emergencyCount] = unit;
    ++city.emergencyCount;
    std::cout << "Emergency unit added successfully.\n";
}

void viewEmergencyUnits(const CityData& city) {
    if (city.emergencyCount == 0) {
        std::cout << "No emergency unit records.\n";
        return;
    }
    printHeading("Emergency Unit Records");
    printTableRow({"ID", "Type", "Location", "Availability", "Response Status"},
                  {10, 18, 24, 16, 18});
    for (int i = 0; i < city.emergencyCount; ++i) {
        const EmergencyUnit& unit = city.emergencyUnits[i];
        printTableRow({std::to_string(unit.id), UNIT_TYPES[unit.type - 1],
                       unit.location, AVAILABILITIES[unit.availability - 1],
                       RESPONSE_STATUSES[unit.responseStatus - 1]},
                      {10, 18, 24, 16, 18});
    }
    std::cout << "Use Search for full record details.\n";
}

void updateEmergencyUnit(CityData& city) {
    if (city.emergencyCount == 0) {
        std::cout << "No emergency unit records.\n";
        return;
    }
    const int id = readInt("Emergency unit ID to update: ", 1, INT_MAX);
    const int index = findEmergencyUnit(city, id);
    if (index == -1) {
        std::cout << "Emergency unit not found.\n";
        return;
    }
    EmergencyUnit replacement;
    replacement.id = id;
    readEmergencyFields(replacement);
    city.emergencyUnits[index] = replacement;
    std::cout << "Emergency unit updated successfully.\n";
}

void deleteEmergencyUnit(CityData& city) {
    if (city.emergencyCount == 0) {
        std::cout << "No emergency unit records.\n";
        return;
    }
    const int id = readInt("Emergency unit ID to delete: ", 1, INT_MAX);
    const int index = findEmergencyUnit(city, id);
    if (index == -1) {
        std::cout << "Emergency unit not found.\n";
        return;
    }
    for (int i = index; i < city.emergencyCount - 1; ++i) {
        city.emergencyUnits[i] = city.emergencyUnits[i + 1];
    }
    city.emergencyUnits[city.emergencyCount - 1] = EmergencyUnit{};
    --city.emergencyCount;
    std::cout << "Emergency unit deleted successfully.\n";
}

void searchEmergencyUnit(const CityData& city) {
    if (city.emergencyCount == 0) {
        std::cout << "No emergency unit records.\n";
        return;
    }
    const int id = readInt("Emergency unit ID to search: ", 1, INT_MAX);
    const int index = findEmergencyUnit(city, id);
    if (index == -1) {
        std::cout << "Emergency unit not found.\n";
        return;
    }
    printHeading("Emergency Unit Details");
    printEmergencyUnit(city.emergencyUnits[index]);
}

} // namespace

void emergencyMenu(CityData& city) {
    while (true) {
        printHeading("EMERGENCY SERVICES MANAGEMENT");
        std::cout << "[1] Add Emergency Unit\n[2] View Emergency Units\n"
                  << "[3] Update Emergency Unit\n[4] Delete Emergency Unit\n"
                  << "[5] Search Emergency Unit\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 5);
        switch (choice) {
            case 1: addEmergencyUnit(city); break;
            case 2: viewEmergencyUnits(city); break;
            case 3: updateEmergencyUnit(city); break;
            case 4: deleteEmergencyUnit(city); break;
            case 5: searchEmergencyUnit(city); break;
            case 0: return;
        }
    }
}

} // namespace civicore
