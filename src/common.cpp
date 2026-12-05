#include "common.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace civicore {
const char* const TRAFFIC_LEVELS[3] = {"Low", "Moderate", "High"};
const char* const ROAD_CONDITIONS[4] = {
    "Good", "Fair", "Poor", "Under Maintenance"};
const char* const FACILITY_TYPES[5] = {
    "School", "Hospital", "Park", "Government Office", "Evacuation Center"};
const char* const FACILITY_STATUSES[3] = {
    "Operational", "Under Maintenance", "Closed"};
const char* const UNIT_TYPES[4] = {
    "Ambulance", "Fire Station", "Police Station", "Emergency Response Unit"};
const char* const AVAILABILITIES[2] = {"Available", "Unavailable"};
const char* const RESPONSE_STATUSES[3] = {"Standby", "Responding", "Maintenance"};
const char* const UTILITY_TYPES[4] = {
    "Water", "Electricity", "Waste Management", "Other"};
const char* const UTILITY_STATUSES[3] = {
    "Operational", "Interrupted", "Under Maintenance"};
const char* const USAGE_LEVELS[4] = {"Low", "Moderate", "High", "Critical"};
const char* const REQUEST_CATEGORIES[5] = {
    "Road Damage", "Water Interruption", "Electricity Problem",
    "Waste Collection", "Other"};
const char* const PRIORITIES[4] = {"Low", "Medium", "High", "Critical"};
const char* const REQUEST_STATUSES[3] = {"Pending", "In Progress", "Resolved"};

namespace {
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputClosed();
    }
    return line;
}

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}
} // namespace

int readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::istringstream input(readLine(prompt));
        long long number = 0;
        char extra = '\0';
        // Reject fractional values, overflow and trailing non-space characters.
        if ((input >> number) && !(input >> extra) &&
            number >= minimum && number <= maximum) {
            return static_cast<int>(number);
        }
        std::cout << "Invalid input. Enter a whole number from "
                  << minimum << " to " << maximum << ".\n";
    }
}

std::string readText(const std::string& prompt) {
    while (true) {
        std::string value = trim(readLine(prompt));
        if (value.empty()) {
            std::cout << "This field is required. Enter nonempty text.\n";
            continue;
        }
        if (value.size() > static_cast<std::size_t>(MAX_TEXT_LENGTH)) {
            std::cout << "Text is too long. Maximum length is "
                      << MAX_TEXT_LENGTH << " bytes.\n";
            continue;
        }
        bool hasControl = false;
        for (unsigned char character : value) {
            if (character < 32 || character == 127) {
                hasControl = true;
                break;
            }
        }
        if (hasControl) {
            std::cout << "Invalid text. Do not include control characters.\n";
            continue;
        }
        return value;
    }
}

int readChoice(const std::string& label, const char* const options[], int count) {
    std::cout << label << ":\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "  [" << i + 1 << "] " << options[i] << '\n';
    }
    return readInt("Select an option: ", 1, count);
}

void printHeading(const std::string& title) {
    std::cout << "\n=============================================\n"
              << title << "\n=============================================\n";
}

void printTableRow(std::initializer_list<std::string> cells,
                   std::initializer_list<int> widths) {
    auto width = widths.begin();
    for (const std::string& cell : cells) {
        const int columnWidth = width != widths.end() ? *width++ : 20;
        std::string display = cell;
        if (display.size() > static_cast<std::size_t>(columnWidth)) {
            display = display.substr(0, static_cast<std::size_t>(columnWidth - 3)) + "...";
        }
        std::cout << std::left << std::setw(columnWidth) << display << " | ";
    }
    std::cout << '\n' << std::right;
}
} // namespace civicore
