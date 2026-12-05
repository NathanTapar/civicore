#include "requests.h"

#include <climits>
#include <iostream>

namespace civicore {
namespace {

int findRequest(const CityData& city, int id) {
    for (int i = 0; i < city.requestCount; ++i) {
        if (city.requests[i].id == id) {
            return i;
        }
    }
    return -1;
}

void readRequestFields(ServiceRequest& request) {
    request.requester = readText("Requester: ");
    request.category = readChoice("Request category", REQUEST_CATEGORIES, 5);
    request.location = readText("Location: ");
    request.priority = readChoice("Priority", PRIORITIES, 4);
    request.status = readChoice("Request status", REQUEST_STATUSES, 3);
}

void printRequest(const ServiceRequest& request) {
    std::cout << "ID: " << request.id
              << "\nRequester: " << request.requester
              << "\nCategory: " << REQUEST_CATEGORIES[request.category - 1]
              << "\nLocation: " << request.location
              << "\nPriority: " << PRIORITIES[request.priority - 1]
              << "\nStatus: " << REQUEST_STATUSES[request.status - 1] << '\n';
}

void addRequest(CityData& city) {
    if (city.requestCount == MAX_RECORDS) {
        std::cout << "Service request records are full.\n";
        return;
    }
    ServiceRequest request;
    request.id = readInt("Request ID: ", 1, INT_MAX);
    if (findRequest(city, request.id) != -1) {
        std::cout << "A request with that ID already exists.\n";
        return;
    }
    readRequestFields(request);
    city.requests[city.requestCount] = request;
    ++city.requestCount;
    std::cout << "Service request added successfully.\n";
}

void viewRequests(const CityData& city) {
    if (city.requestCount == 0) {
        std::cout << "No service request records.\n";
        return;
    }
    printHeading("Service Request Records");
    printTableRow({"ID", "Requester", "Category", "Location", "Priority", "Status"},
                  {10, 20, 18, 20, 12, 14});
    for (int i = 0; i < city.requestCount; ++i) {
        const ServiceRequest& request = city.requests[i];
        printTableRow({std::to_string(request.id), request.requester,
                       REQUEST_CATEGORIES[request.category - 1], request.location,
                       PRIORITIES[request.priority - 1],
                       REQUEST_STATUSES[request.status - 1]},
                      {10, 20, 18, 20, 12, 14});
    }
    std::cout << "Use Search for full record details.\n";
}

void updateRequest(CityData& city) {
    if (city.requestCount == 0) {
        std::cout << "No service request records.\n";
        return;
    }
    const int id = readInt("Request ID to update: ", 1, INT_MAX);
    const int index = findRequest(city, id);
    if (index == -1) {
        std::cout << "Service request not found.\n";
        return;
    }
    ServiceRequest replacement;
    replacement.id = id;
    readRequestFields(replacement);
    city.requests[index] = replacement;
    std::cout << "Service request updated successfully.\n";
}

void deleteRequest(CityData& city) {
    if (city.requestCount == 0) {
        std::cout << "No service request records.\n";
        return;
    }
    const int id = readInt("Request ID to delete: ", 1, INT_MAX);
    const int index = findRequest(city, id);
    if (index == -1) {
        std::cout << "Service request not found.\n";
        return;
    }
    for (int i = index; i < city.requestCount - 1; ++i) {
        city.requests[i] = city.requests[i + 1];
    }
    city.requests[city.requestCount - 1] = ServiceRequest{};
    --city.requestCount;
    std::cout << "Service request deleted successfully.\n";
}

void searchRequest(const CityData& city) {
    if (city.requestCount == 0) {
        std::cout << "No service request records.\n";
        return;
    }
    const int id = readInt("Request ID to search: ", 1, INT_MAX);
    const int index = findRequest(city, id);
    if (index == -1) {
        std::cout << "Service request not found.\n";
        return;
    }
    printHeading("Service Request Details");
    printRequest(city.requests[index]);
}

void updateRequestStatus(CityData& city) {
    if (city.requestCount == 0) {
        std::cout << "No service request records.\n";
        return;
    }
    const int id = readInt("Request ID to update status: ", 1, INT_MAX);
    const int index = findRequest(city, id);
    if (index == -1) {
        std::cout << "Service request not found.\n";
        return;
    }
    const int status = readChoice("Request status", REQUEST_STATUSES, 3);
    city.requests[index].status = status;
    std::cout << "Request status updated successfully.\n";
}

} // namespace

void requestsMenu(CityData& city) {
    while (true) {
        printHeading("CITIZEN SERVICE REQUESTS MANAGEMENT");
        std::cout << "[1] Submit Request\n[2] View Requests\n[3] Update Request\n"
                  << "[4] Delete Request\n[5] Search Request\n"
                  << "[6] Update Request Status\n[0] Back\n";
        const int choice = readInt("Enter your choice: ", 0, 6);
        switch (choice) {
            case 1: addRequest(city); break;
            case 2: viewRequests(city); break;
            case 3: updateRequest(city); break;
            case 4: deleteRequest(city); break;
            case 5: searchRequest(city); break;
            case 6: updateRequestStatus(city); break;
            case 0: return;
        }
    }
}

} // namespace civicore
