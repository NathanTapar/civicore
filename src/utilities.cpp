#include "utilities.h"

#include <climits>
#include <iostream>

namespace civicore {
namespace {

int findUtility(const CityData& city, int id) {
    for (int i = 0; i < city.utilityCount; ++i) {
        if (city.utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

void readUtilityFields(Utility& utility) {
    utility.type = readChoice("Utility type", UTILITY_TYPES, 4);
    utility.area = readText("Area: ");
    utility.status = readChoice("Utility status", UTILITY_STATUSES, 3);
    utility.usageLevel = readChoice("Usage level", USAGE_LEVELS, 4);
}

void printUtility(const Utility& utility) {
    std::cout << "ID: " << utility.id
              << "\nType: " << UTILITY_TYPES[utility.type - 1]
              << "\nArea: " << utility.area
              << "\nStatus: " << UTILITY_STATUSES[utility.status - 1]
              << "\nUsage level: " << USAGE_LEVELS[utility.usageLevel - 1] << '\n';
}

void addUtility(CityData& city) {
    if (city.utilityCount == MAX_RECORDS) {
        std::cout << "Utility records are full.\n";
        return;
    }
    Utility utility;
    utility.id = readInt("Utility ID: ", 1, INT_MAX);
    if (findUtility(city, utility.id) != -1) {
        std::cout << "A utility with that ID already exists.\n";
        return;
    }
    readUtilityFields(utility);
    city.utilities[city.utilityCount] = utility;
    ++city.utilityCount;
    std::cout << "Utility added successfully.\n";
}

void viewUtilities(const CityData& city) {
    if (city.utilityCount == 0) {
        std::cout << "No utility records.\n";
        return;
    }
    printHeading("Utility Records");
    printTableRow({"ID", "Type", "Area", "Status", "Usage Level"},
                  {10, 18, 24, 18, 14});
    for (int i = 0; i < city.utilityCount; ++i) {
        const Utility& utility = city.utilities[i];
        printTableRow({std::to_string(utility.id), UTILITY_TYPES[utility.type - 1],
                       utility.area, UTILITY_STATUSES[utility.status - 1],
                       USAGE_LEVELS[utility.usageLevel - 1]},
                      {10, 18, 24, 18, 14});
    }
    std::cout << "Use Search for full record details.\n";
}

void updateUtility(CityData& city) {
    if (city.utilityCount == 0) {
        std::cout << "No utility records.\n";
        return;
    }
    const int id = readInt("Utility ID to update: ", 1, INT_MAX);
    const int index = findUtility(city, id);
    if (index == -1) {
        std::cout << "Utility not found.\n";
        return;
    }
    Utility replacement;
    replacement.id = id;
    readUtilityFields(replacement);
    city.utilities[index] = replacement;
    std::cout << "Utility updated successfully.\n";
}

void deleteUtility(CityData& city) {
    if (city.utilityCount == 0) {
        std::cout << "No utility records.\n";
        return;
    }
    const int id = readInt("Utility ID to delete: ", 1, INT_MAX);
    const int index = findUtility(city, id);
    if (index == -1) {
        std::cout << "Utility not found.\n";
        return;
    }
    for (int i = index; i < city.utilityCount - 1; ++i) {
        city.utilities[i] = city.utilities[i + 1];
    }
    city.utilities[city.utilityCount - 1] = Utility{};
    --city.utilityCount;
    std::cout << "Utility deleted successfully.\n";
}

void searchUtility(const CityData& city) {
    if (city.utilityCount == 0) {
        std::cout << "No utility records.\n";
        return;
    }
    const int id = readInt("Utility ID to search: ", 1, INT_MAX);
    const int index = findUtility(city, id);
    if (index == -1) {
        std::cout << "Utility not found.\n";
        return;
    }
    printHeading("Utility Details");
    printUtility(city.utilities[index]);
}

} // namespace

void utilitiesMenu(CityData& city) {
    while (true) {
        printHeading("UTILITY MANAGEMENT");
        std::cout << "[1] Add Utility\n[2] View Utilities\n[3] Update Utility\n"
                  << "[4] Delete Utility\n[5] Search Utility\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 5);
        switch (choice) {
            case 1: addUtility(city); break;
            case 2: viewUtilities(city); break;
            case 3: updateUtility(city); break;
            case 4: deleteUtility(city); break;
            case 5: searchUtility(city); break;
            case 0: return;
        }
    }
}

} // namespace civicore
