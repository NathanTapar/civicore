# System architecture

CiviCore is a single-process, menu-driven C++17 console application. A `CityData` object owns the current session's records and district connectivity matrix. Plain functions receive that object by reference to change records or by const reference to inspect them. There is no database, file persistence, network connection, or external application dependency.

## Components and responsibilities

| Files | Responsibility |
| --- | --- |
| `include/common.h` | Defines the record structures, `CityData`, limits, enum-label arrays, input helper declarations, and `InputClosed` exception |
| `src/common.cpp` | Reads and validates complete input lines, trims required text, prints headings and aligned table rows |
| `src/main.cpp` | Creates one session, displays the main menu, dispatches module calls, and handles closed input or allocation failure |
| `src/roads.cpp` | Road CRUD operations, table/detail output, and road module menu |
| `src/facilities.cpp` | Facility CRUD operations and menu |
| `src/emergency.cpp` | Emergency unit CRUD operations and menu |
| `src/utilities.cpp` | Utility CRUD operations and menu |
| `src/requests.cpp` | Request CRUD operations, dedicated status updates, and menu |
| `src/search.cpp` | Manual linear and binary road searches and the Search & Sort Center |
| `src/sorting.cpp` | Stable Bubble Sort by road ID, name or traffic level and the road sort menu |
| `src/matrix.cpp` | Four-district matrix display, symmetric connection edits, and connection counts |
| `src/statistics.cpp` | Array traversals for current totals and a dynamic traffic-score report |
| `build.ps1` | Discovers a compiler and builds the application or C++ tests |
| `tests/` | Direct C++ checks and scripted console sessions |

Module headers expose the public functions needed by the main menu or other modules. Helpers used by only one source file live in anonymous namespaces. All application functions and record types use the `civicore` namespace.

## Session data

`main()` constructs `CityData city`. Its five counts are initially zero, and each count identifies the used portion of its matching 100-element fixed array. For example, valid Road records occupy `roads[0]` through `roads[roadCount - 1]`. The unused elements are not displayed or searched.

| Record | Stored fields, in input order |
| --- | --- |
| `Road` | ID, name, location, traffic level, condition |
| `Facility` | ID, name, type, location, capacity, status |
| `EmergencyUnit` | ID, type, location, availability, response status |
| `Utility` | ID, type, area, status, usage level |
| `ServiceRequest` | ID, requester, category, location, priority, status |

IDs are positive integers through `INT_MAX`, are unique within one array, and cannot be changed by an update. Different arrays may use the same ID. Text fields are `std::string` values limited to 80 bytes after trimming. Capacity is a nonnegative integer through `INT_MAX`. Enumerated fields are stored as one-based integers and displayed through shared label arrays; validated input keeps indices inside those arrays.

The matrix starts with the following undirected connections between A (Central), B (North), C (East), and D (South):

```text
    A B C D
A   0 1 1 0
B   1 0 1 1
C   1 1 0 1
D   0 1 1 0
```

This district network is independent of the Road record array. A Road stores a location description, not two district endpoints; therefore record CRUD operations do not infer or alter matrix links. Matrix edits and all records are discarded when the program closes.

## Control and data flow

```mermaid
flowchart TD
    Start[main creates CityData] --> Main[Main menu]
    Main --> Modules[Roads / facilities / emergency / utilities / requests]
    Main --> Stats[City Statistics]
    Main --> Algorithms[Search and Sort Center]
    Main --> Info[System Information]
    Modules --> Input[Shared validated input]
    Input --> Action[Find, add, update, delete or display records]
    Action --> Data[CityData arrays and counts]
    Data --> Modules
    Stats --> Totals[Traverse current arrays]
    Stats --> Matrix[District matrix]
    Stats --> Dynamic[Temporary traffic array]
    Algorithms --> Data
    Modules --> Main
    Stats --> Main
    Algorithms --> Main
    Info --> Main
    Main --> Exit[Exit destroys session data]
```

1. The main menu reads a whole-number choice using `readInt` and calls the selected module.
2. A module loops until `[0] Back`. Actions use shared input helpers and then operate on the used part of the relevant array.
3. Read-only actions receive const references. Successful mutations change the same `CityData` object, so statistics and other menus immediately observe them.
4. When an action finishes, its module menu appears again. Closing the input stream throws `InputClosed`, which reaches the top-level handler and exits safely.

## CRUD operations

**Add:** Check the 100-record limit before asking for input. Read a valid positive ID, search the array for a duplicate, and return immediately if it already exists. Read the remaining fields into a local record. Only after all fields are complete, store it at `array[count]` and increment the count.

**View and search:** Empty arrays produce a message before an ID is requested. View traverses used elements in the current array order and prints a table. Long text may be shortened to fit the table; an ID search prints full labeled details. Searches use explicit loops and return a matching array index or `-1`.

**Update:** Find the existing record by ID. Collect all replacement non-ID fields in a local record, retain the original ID, and assign the replacement only after every field succeeds. An input closure while collecting fields leaves the original record unchanged. Request status changes use a separate action that reads a valid status before assigning that field.

**Delete:** Find the ID, then move every later used element one position left. Clear the vacated final element and decrease the count. This keeps the used array contiguous and allows the slot to be reused. Deletion takes effect immediately.

## Input and output boundary

`readInt` reads an entire line and accepts it only when it contains one whole number inside the requested inclusive range. Trailing non-space characters, fractions, overflow, blanks and invalid selections are rejected. `readChoice` displays valid numbered enum labels and delegates range checking to `readInt`. `readText` trims surrounding whitespace, rejects empty values, enforces the 80-byte limit and rejects control characters.

`printHeading` provides a consistent separator. `printTableRow` formats columns using the widths supplied by a module and shortens overflowing cells. Menus use `[n]` choices and `Enter your choice: `.

## Algorithms and reports

The Road module and Search & Sort Center share manual search/sort functions. Linear search works in any array order. The binary-search function expects ascending IDs. Its menu caller copies the active roads into a temporary fixed array, Bubble Sorts that copy by ID, then searches it; live record order is preserved.

Bubble Sort compares adjacent records and swaps only when the selected key is greater. Equal keys are not swapped, making the algorithm stable. Name comparisons are case-sensitive `std::string` comparisons. Traffic values are ordered numerically as Low (1), Moderate (2), High (3). An early-exit flag stops an already sorted pass. Choosing an explicit sort changes the live Road array order.

City Statistics calculates counts by traversing the current arrays. Its `[1]` action opens the matrix menu. Each matrix edit writes both `[from][to]` and `[to][from]`, rejects self-connections, and accepts only zero or one. Per-district counts traverse a row, while total links count only the upper triangle to avoid counting each two-way link twice.

City Statistics `[2]` allocates an integer array of exactly `roadCount` elements with `new[]`, copies traffic values into it, and traverses values using pointers and dereferencing. The report displays pointer/element addresses and a high-traffic count, then calls `delete[]` and assigns `nullptr`. An empty Road array skips allocation; an allocation failure reports the problem and returns.

## Build and verification boundaries

The application requires a C++17 compiler and standard library. `build.ps1` checks `g++`, `clang++` and MSVC; when needed, Visual Studio discovery through `vswhere` locates the MSVC environment script. `-Tests` replaces `main.cpp` with `tests/test_algorithms.cpp`, producing `build/test_algorithms.exe`. Python 3 runs the independent console test driver and records transcripts and JSON results under `build/`. Final executed outcomes belong in `Test_Report.md`.

This architecture documents the supplied written brief and current source. No instructor PDF was supplied, so separate PDF-only requirements cannot be certified.
