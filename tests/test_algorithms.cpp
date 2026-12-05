// Standalone C++17 tests. Link all src/*.cpp except main.cpp.
// Standard-library algorithms are used only here as independent test oracles.
#include "algorithms.h"
#include "emergency.h"
#include "facilities.h"
#include "matrix.h"
#include "requests.h"
#include "roads.h"
#include "statistics.h"
#include "utilities.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <new>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

// Test-only instrumentation observes the application's actual new[]/delete[].
// No counters or allocator overrides are added to application sources.
namespace allocation_probe {
std::size_t allocated = 0;
std::size_t released = 0;
bool failNextArray = false;
}
void* operator new[](std::size_t size) {
    if (allocation_probe::failNextArray) {
        allocation_probe::failNextArray = false;
        throw std::bad_alloc();
    }
    void* memory = std::malloc(size == 0 ? 1 : size);
    if (memory == nullptr) throw std::bad_alloc();
    ++allocation_probe::allocated;
    return memory;
}
void operator delete[](void* memory) noexcept {
    if (memory != nullptr) ++allocation_probe::released;
    std::free(memory);
}
void operator delete[](void* memory, std::size_t) noexcept {
    ::operator delete[](memory);
}
void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    try { return ::operator new[](size); }
    catch (...) { return nullptr; }
}
void operator delete[](void* memory, const std::nothrow_t&) noexcept {
    ::operator delete[](memory);
}

namespace {
using namespace civicore;
int assertions = 0;
int groups = 0;

void check(bool condition, const std::string& explanation) {
    ++assertions;
    if (!condition) throw std::runtime_error(explanation);
}

class ConsoleCapture {
    std::istringstream input;
    std::ostringstream output;
    std::streambuf* originalInput;
    std::streambuf* originalOutput;
    std::ios::iostate originalState;
public:
    explicit ConsoleCapture(const std::string& text)
        : input(text), originalInput(std::cin.rdbuf()),
          originalOutput(std::cout.rdbuf()), originalState(std::cin.rdstate()) {
        std::cin.clear();
        std::cin.rdbuf(input.rdbuf());
        std::cout.rdbuf(output.rdbuf());
    }
    ~ConsoleCapture() {
        std::cin.rdbuf(originalInput);
        std::cin.clear(originalState);
        std::cout.rdbuf(originalOutput);
    }
    std::string text() const { return output.str(); }
};

bool same(const Road& a, const Road& b) {
    return std::tie(a.id, a.name, a.location, a.trafficLevel, a.condition) ==
           std::tie(b.id, b.name, b.location, b.trafficLevel, b.condition);
}
bool same(const Facility& a, const Facility& b) {
    return std::tie(a.id, a.name, a.type, a.location, a.capacity, a.status) ==
           std::tie(b.id, b.name, b.type, b.location, b.capacity, b.status);
}
bool same(const EmergencyUnit& a, const EmergencyUnit& b) {
    return std::tie(a.id, a.type, a.location, a.availability, a.responseStatus) ==
           std::tie(b.id, b.type, b.location, b.availability, b.responseStatus);
}
bool same(const Utility& a, const Utility& b) {
    return std::tie(a.id, a.type, a.area, a.status, a.usageLevel) ==
           std::tie(b.id, b.type, b.area, b.status, b.usageLevel);
}
bool same(const ServiceRequest& a, const ServiceRequest& b) {
    return std::tie(a.id, a.requester, a.category, a.location, a.priority, a.status) ==
           std::tie(b.id, b.requester, b.category, b.location, b.priority, b.status);
}
bool sameCityRecords(const CityData& a, const CityData& b) {
    if (a.roadCount != b.roadCount || a.facilityCount != b.facilityCount ||
        a.emergencyCount != b.emergencyCount || a.utilityCount != b.utilityCount ||
        a.requestCount != b.requestCount) return false;
    for (int i = 0; i < MAX_RECORDS; ++i) {
        if (!same(a.roads[i], b.roads[i]) || !same(a.facilities[i], b.facilities[i]) ||
            !same(a.emergencyUnits[i], b.emergencyUnits[i]) ||
            !same(a.utilities[i], b.utilities[i]) || !same(a.requests[i], b.requests[i]))
            return false;
    }
    return true;
}

void randomizedAlgorithms() {
    check(linearSearchRoad(nullptr, 0, 1) == -1, "linear empty");
    check(binarySearchRoad(nullptr, 0, 1) == -1, "binary empty");
    bubbleSortRoads(nullptr, 0, RoadSortField::Id);
    std::mt19937 generator(20261203U);
    for (int count = 1; count <= MAX_RECORDS; ++count) {
        for (int iteration = 0; iteration < 8; ++iteration) {
            std::vector<int> ids(static_cast<std::size_t>(count));
            std::iota(ids.begin(), ids.end(), 1);
            std::shuffle(ids.begin(), ids.end(), generator);
            std::vector<Road> roads;
            for (int i = 0; i < count; ++i) {
                Road road;
                road.id = ids[static_cast<std::size_t>(i)] * 3;
                road.name = "Name" + std::to_string(generator() % 7);
                road.location = "OriginalPosition" + std::to_string(i);
                road.trafficLevel = static_cast<int>(generator() % 3) + 1;
                road.condition = static_cast<int>(generator() % 4) + 1;
                roads.push_back(road);
            }
            for (int i = 0; i < count; ++i)
                check(linearSearchRoad(roads.data(), count, roads[static_cast<std::size_t>(i)].id) == i,
                      "linear exact index for permuted IDs");
            check(linearSearchRoad(roads.data(), count, 1) == -1, "linear missing ID");
            for (RoadSortField field : {RoadSortField::Id, RoadSortField::Name, RoadSortField::TrafficLevel}) {
                auto actual = roads;
                auto expected = roads;
                std::stable_sort(expected.begin(), expected.end(), [field](const Road& a, const Road& b) {
                    if (field == RoadSortField::Id) return a.id < b.id;
                    if (field == RoadSortField::Name) return a.name < b.name;
                    return a.trafficLevel < b.trafficLevel;
                });
                bubbleSortRoads(actual.data(), count, field);
                for (int i = 0; i < count; ++i)
                    check(same(actual[static_cast<std::size_t>(i)], expected[static_cast<std::size_t>(i)]),
                          "bubble sort equals stable standard-library oracle");
                if (field == RoadSortField::Id) {
                    for (int i = 0; i < count; ++i)
                        check(binarySearchRoad(actual.data(), count, actual[static_cast<std::size_t>(i)].id) == i,
                              "binary exact first/middle/last indexes");
                    check(binarySearchRoad(actual.data(), count, 1) == -1, "binary below range");
                    check(binarySearchRoad(actual.data(), count, count * 3 + 1) == -1, "binary above range");
                    check(binarySearchRoad(actual.data(), count, 4) == -1, "binary gap");
                }
            }
        }
    }
    Road endpoints[] = {{INT_MAX, "Last", "End", 3, 4}, {1, "First", "Start", 1, 1}};
    bubbleSortRoads(endpoints, 2, RoadSortField::Id);
    check(binarySearchRoad(endpoints, 2, 1) == 0, "minimum positive ID");
    check(binarySearchRoad(endpoints, 2, INT_MAX) == 1, "maximum int ID");
    Road equalKeys[] = {{5, "Same", "First", 2, 1},
                        {5, "Same", "Second", 2, 4},
                        {5, "Same", "Third", 2, 3}};
    for (RoadSortField field : {RoadSortField::Id, RoadSortField::Name, RoadSortField::TrafficLevel}) {
        bubbleSortRoads(equalKeys, 3, field);
        check(equalKeys[0].location == "First" && equalKeys[1].location == "Second" &&
              equalKeys[2].location == "Third", "every equal sort key preserves input order");
    }
}

void exhaustiveConnectivity() {
    CityData city;
    const int degrees[] = {2, 3, 3, 2};
    for (int district = 0; district < DISTRICT_COUNT; ++district)
        check(countDistrictConnections(city.connectivity, district) == degrees[district], "initial district degree");
    check(countRoadLinks(city.connectivity) == 5, "initial unique links");
    // Four districts have six independent undirected edges: exhaust all 64 graphs.
    for (unsigned mask = 0; mask < 64; ++mask) {
        int matrix[DISTRICT_COUNT][DISTRICT_COUNT] = {};
        int oracleDegrees[DISTRICT_COUNT] = {};
        int oracleLinks = 0;
        unsigned edge = 0;
        for (int row = 0; row < DISTRICT_COUNT; ++row) {
            for (int column = row + 1; column < DISTRICT_COUNT; ++column, ++edge) {
                if ((mask & (1U << edge)) != 0) {
                    matrix[row][column] = matrix[column][row] = 1;
                    ++oracleDegrees[row]; ++oracleDegrees[column]; ++oracleLinks;
                }
            }
        }
        check(countRoadLinks(matrix) == oracleLinks, "unique links over all possible graphs");
        for (int district = 0; district < DISTRICT_COUNT; ++district)
            check(countDistrictConnections(matrix, district) == oracleDegrees[district], "degrees over all graphs");
    }
    {
        ConsoleCapture console("1\n1\n4\n1\n2\n0\n");
        matrixMenu(city);
        check(city.connectivity[0][3] == 1 && city.connectivity[3][0] == 1, "matrix edit sets both directions");
        check(console.text().find("Total unique road links: 6") != std::string::npos, "matrix menu reports six links");
    }
    {
        ConsoleCapture console("1\n1\n4\n0\n1\n2\n2\n2\n0\n");
        matrixMenu(city);
        check(city.connectivity[0][3] == 0 && city.connectivity[3][0] == 0, "matrix disconnect symmetric");
        check(city.connectivity[1][1] == 0, "self connection rejected");
        check(console.text().find("itself") != std::string::npos, "self connection explanation");
        check(countRoadLinks(city.connectivity) == 5, "self rejection preserves graph");
    }
    for (const std::string& prefix : {std::string("1\n"), std::string("1\n1\n"),
                                      std::string("1\n1\n4\n")}) {
        CityData before = city;
        ConsoleCapture console(prefix);
        bool closed = false;
        try { matrixMenu(city); } catch (const InputClosed&) { closed = true; }
        check(closed, "matrix partial edit propagates EOF");
        for (int row = 0; row < DISTRICT_COUNT; ++row)
            for (int column = 0; column < DISTRICT_COUNT; ++column)
                check(city.connectivity[row][column] == before.connectivity[row][column],
                      "matrix partial edit preserves each cell");
    }
}

void statisticsFromActualArrays() {
    CityData city;
    auto stats = calculateStatistics(city);
    check(stats.totalRoads == 0 && stats.highTrafficRoads == 0 && stats.publicFacilities == 0 &&
          stats.emergencyUnits == 0 && stats.availableEmergencyUnits == 0 && stats.totalUtilities == 0 &&
          stats.operationalUtilities == 0 && stats.totalRequests == 0 && stats.pendingRequests == 0 &&
          stats.inProgressRequests == 0 && stats.resolvedRequests == 0, "all empty statistics zero");
    city.roadCount = 7; city.facilityCount = 2; city.emergencyCount = 5;
    city.utilityCount = 6; city.requestCount = 8;
    for (int i = 0; i < city.roadCount; ++i) city.roads[i].trafficLevel = 1 + i % 3;
    for (int i = 0; i < city.emergencyCount; ++i) city.emergencyUnits[i].availability = 1 + i % 2;
    for (int i = 0; i < city.utilityCount; ++i) city.utilities[i].status = 1 + i % 3;
    for (int i = 0; i < city.requestCount; ++i) city.requests[i].status = 1 + i % 3;
    // Deliberately populated unused slots must not contribute to totals.
    city.roads[99].trafficLevel = 3; city.emergencyUnits[99].availability = 1;
    city.utilities[99].status = 1; city.requests[99].status = 1;
    stats = calculateStatistics(city);
    check(stats.totalRoads == 7 && stats.highTrafficRoads == 2, "actual road counts");
    check(stats.publicFacilities == 2, "actual facility count");
    check(stats.emergencyUnits == 5 && stats.availableEmergencyUnits == 3, "actual available units");
    check(stats.totalUtilities == 6 && stats.operationalUtilities == 2, "actual operational utilities");
    check(stats.totalRequests == 8 && stats.pendingRequests == 3 &&
          stats.inProgressRequests == 3 && stats.resolvedRequests == 2, "actual request states");
    city.roadCount = city.facilityCount = city.emergencyCount = city.utilityCount = city.requestCount = MAX_RECORDS;
    for (int i = 0; i < MAX_RECORDS; ++i) {
        city.roads[i].trafficLevel = 3; city.emergencyUnits[i].availability = 1;
        city.utilities[i].status = 1; city.requests[i].status = 3;
    }
    stats = calculateStatistics(city);
    check(stats.totalRoads == 100 && stats.highTrafficRoads == 100 && stats.publicFacilities == 100 &&
          stats.emergencyUnits == 100 && stats.availableEmergencyUnits == 100 && stats.totalUtilities == 100 &&
          stats.operationalUtilities == 100 && stats.totalRequests == 100 && stats.pendingRequests == 0 &&
          stats.inProgressRequests == 0 && stats.resolvedRequests == 100, "all maximum-size totals");
}

void transactionalEof() {
    using Menu = void (*)(CityData&);
    const Menu menus[] = {roadsMenu, facilitiesMenu, emergencyMenu, utilitiesMenu, requestsMenu};
    const std::vector<std::vector<std::string>> fields = {
        {"Replacement Road", "New Location", "3", "4"},
        {"Replacement Facility", "5", "New Location", "0", "3"},
        {"4", "New Location", "2", "3"},
        {"4", "New Area", "3", "4"},
        {"Replacement Citizen", "5", "New Location", "4", "3"}};
    for (int module = 0; module < 5; ++module) {
        for (bool updating : {false, true}) {
            for (std::size_t prefix = 0; prefix < fields[static_cast<std::size_t>(module)].size(); ++prefix) {
                CityData city;
                city.roadCount = city.facilityCount = city.emergencyCount = city.utilityCount = city.requestCount = 1;
                city.roads[0] = {17, "Original Road", "Original Location", 1, 1};
                city.facilities[0] = {17, "Original Facility", 1, "Original Location", 25, 1};
                city.emergencyUnits[0] = {17, 1, "Original Location", 1, 1};
                city.utilities[0] = {17, 1, "Original Area", 1, 1};
                city.requests[0] = {17, "Original Citizen", 1, "Original Location", 1, 1};
                const CityData before = city;
                std::string text = updating ? "3\n17\n" : "1\n18\n";
                for (std::size_t i = 0; i < prefix; ++i) text += fields[static_cast<std::size_t>(module)][i] + '\n';
                ConsoleCapture console(text);
                bool closed = false;
                try { menus[module](city); } catch (const InputClosed&) { closed = true; }
                check(closed, "incomplete operation propagates EOF");
                check(sameCityRecords(city, before), "every truncated add/update leaves all arrays unchanged");
                check(console.text().find("successfully") == std::string::npos, "incomplete operation prints no success");
            }
        }
    }
    CityData city; city.requestCount = 1; city.requests[0].id = 17;
    ConsoleCapture console("6\n17\n");
    try { requestsMenu(city); } catch (const InputClosed&) {}
    check(city.requests[0].status == 1, "EOF preserves dedicated request status");
}

void sharedInputBoundaries() {
    {
        ConsoleCapture console("2x\n2.5\n\n2147483648\n-2147483649\n0\n 42  \n");
        check(readInt("number", 1, 100) == 42, "integer validation rejects complete invalid lines");
    }
    {
        ConsoleCapture console("0\n");
        check(readInt("capacity", 0, INT_MAX) == 0, "zero capacity accepted");
    }
    {
        ConsoleCapture console("2147483647\n");
        check(readInt("ID", 1, INT_MAX) == INT_MAX, "maximum int accepted");
    }
    {
        ConsoleCapture console("\n   \n" + std::string(81, 'X') + "\nControl\tInside\n  " + std::string(80, 'N') + "  \n");
        check(readText("text") == std::string(80, 'N'), "text empty/control/length rejection and trim");
    }
    {
        ConsoleCapture console("");
        bool closed = false;
        try { (void)readInt("ID", 1, 10); } catch (const InputClosed&) { closed = true; }
        check(closed, "input EOF throws once");
    }
}

void realTrafficAllocationBalance() {
    CityData city;
    {
        ConsoleCapture console("");
        const auto allocated = allocation_probe::allocated;
        const auto released = allocation_probe::released;
        trafficMemoryReport(city);
        check(allocation_probe::allocated == allocated && allocation_probe::released == released,
              "empty report performs no array allocation");
    }
    city.roadCount = 3;
    city.roads[0] = {9, "First", "A", 2, 1};
    city.roads[1] = {8, "Second", "B", 3, 1};
    city.roads[2] = {7, "Third", "C", 3, 1};
    {
        ConsoleCapture console("");
        const auto allocated = allocation_probe::allocated;
        const auto released = allocation_probe::released;
        allocation_probe::failNextArray = true;
        trafficMemoryReport(city);
        check(!allocation_probe::failNextArray, "failure probe intercepted real array request");
        check(allocation_probe::allocated == allocated && allocation_probe::released == released,
              "failed allocation performs no allocation or release");
        check(console.text().find("Unable to allocate memory") != std::string::npos,
              "failed allocation returns with diagnostic");
        check(city.roadCount == 3 && city.roads[0].trafficLevel == 2, "failed allocation preserves stored records");
    }
    for (int repetition = 0; repetition < 25; ++repetition) {
        ConsoleCapture console("");
        const auto allocated = allocation_probe::allocated;
        const auto released = allocation_probe::released;
        trafficMemoryReport(city);
        check(allocation_probe::allocated == allocated + 1, "traffic report actually allocates exactly one array");
        check(allocation_probe::released == released + 1, "traffic report actually releases exactly one array");
        const std::string text = console.text();
        check(text.find("Dereferenced first score (*trafficData): 2") != std::string::npos, "report dereferences actual first score");
        check(text.find("High Traffic Roads: 2") != std::string::npos, "report counts actual high scores");
        check(text.find("Pointer reset to nullptr: yes") != std::string::npos, "report pointer reset");
        check(city.roadCount == 3 && city.roads[0].trafficLevel == 2, "report preserves stored records");
    }
    std::cout << "Allocation probe: 25 nonempty reports each allocated/released one array; empty report allocated zero; simulated allocation failure handled.\n";
}

void run(const char* name, void (*test)()) {
    test();
    ++groups;
    std::cout << "PASS: " << name << '\n';
}
} // namespace

int main() {
    try {
        run("manual search and stable bubble sort against 800 randomized oracles", randomizedAlgorithms);
        run("all 64 connectivity graphs and symmetric menu edits", exhaustiveConnectivity);
        run("statistics from empty, mixed and full actual arrays", statisticsFromActualArrays);
        run("EOF at every add/update field boundary in all five modules", transactionalEof);
        run("whole-line input, integer and text boundaries", sharedInputBoundaries);
        run("observed dynamic allocation and deallocation balance", realTrafficAllocationBalance);
        std::cout << "PASS: " << groups << " groups, " << assertions << " assertions.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL after " << groups << " groups and " << assertions
                  << " assertions: " << error.what() << '\n';
        return 1;
    }
}
