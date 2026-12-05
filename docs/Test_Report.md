# CiviCore Test Report

Executed December 3, 2026 (Asia/Manila), using the actual source in this project.

## Environment and results

- Windows x64; Microsoft C++ compiler 19.51.36260; Windows SDK 10.0.26100.0.
- Application: C++17 release build, `/O2 /MT /EHsc /W4 /WX /permissive- /utf-8`. Compilation completed with exit code 0 and no warnings.
- Direct tests: C++17 debug build, `/Od /Zi /RTC1 /MTd`, with the same strict warning flags. Compilation completed with exit code 0 and no warnings.
- Console suite: **19 test methods passed**, zero failures and zero errors. Those methods ran **62 application processes** and recorded 69 successful method/subtest outcomes; those outcome entries are not 69 independent test methods.
- Direct C++ suite: **6 groups passed, 205,889 assertions**, exit code 0.
- No application defects were found during the final tests or independent source review. The complete build and both suites were rerun during release preparation.

Generated evidence is excluded from the GitHub source package. Running the console suite creates `build/test_results.json` and `build/test_transcripts/`. Each transcript includes the exact input, stdout, stderr, executable path, exit code, and elapsed time. The test tables below preserve the executed results.

## Reproduce

From the project folder in PowerShell:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Configuration Release
python .\tests\test_console.py .\build\civicore.exe
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Configuration Debug -Tests
.\build\test_algorithms.exe
```

Python is used only by the console test runner; the application uses standard C++ libraries alone. The direct C++ test executable links all application sources except `src/main.cpp`. Test-only standard-library sorting and searching oracles do not replace the manual application algorithms.

## Executed console cases

Menu numbers below refer to the main dashboard. `record(M, ID, marker)` in the test source builds a complete valid record for module M. The transcript filenames start with the corresponding test method name.

| Test case | Input | Expected output / behavior | Actual output / observation | Result |
|---|---|---|---|---|
| Main dashboard and normal exit | `0` | Display all dashboard destinations; terminate successfully | Dashboard displayed; exit code 0 with Goodbye message | PASS |
| Empty CRUD actions in all five modules | In each module: View, Update, Delete, Search, Back | Empty message without asking for an ID or displaying a record | All five modules returned to their menus, with no data rows | PASS |
| Complete CRUD in all five modules | Add ID 17 with Before fields; View; replace with After fields; View; Search 17; Delete 17; View | One inserted record, all replacement fields, then empty storage | Each module displayed ID 17 before/after replacement and full updated Search details, then an empty dataset | PASS |
| Duplicates, missing IDs, middle deletion | Add IDs 10,20,30; add duplicate 20; update/delete/search 999; delete 20; search 30; View | Reject duplicate and missing records; preserve records after shifted deletion | Duplicate diagnostic, three missing-record diagnostics, remaining IDs 10 and 30 | PASS |
| All enumerated values | Add and search records cycling through every valid enum value in every module | All specified labels accepted and stored | Complete Search output matched every expected type/status/level/priority label | PASS |
| Capacity and reclaimed slots in all five arrays | Add IDs 1..100; attempt extra Add; delete 50; add 1001; attempt extra Add; View | Reject full-array additions; reuse freed space | Each final table had 100 records: 1..100 except 50, plus 1001; both full attempts rejected | PASS |
| Invalid dashboard numbers | Empty line, letters, `1x`, `2.5`, -1,9, values outside int range, then 0 | Retry whole-line parsing and exit safely | Invalid lines rejected; no module records created; process exited 0 | PASS |
| Road ID, text length, enum bounds | IDs 0,-1,letters,overflow then 17; empty/blank/81-byte names then 80-byte name; invalid levels then High and Under Maintenance | Retry rejected fields, preserve entire valid text | Search showed ID 17, full 80-byte name, correct location and final labels | PASS |
| Field-range errors in every module | Empty text; enum 0,too-large,letters; facility capacity -1,overflow,then 0 | Reject invalid values; accept zero capacity | One correct record per module; no crash or input desynchronization | PASS |
| Dedicated request-status action | Empty request status action; add ID 7; change missing ID 999; set 7 to In Progress then Resolved; invalid status selections | Handle empty/missing safely and change only the selected status | ID 7 retained requester fields and displayed In Progress then Resolved | PASS |
| Linear and binary road searches | Insert unsorted IDs 30,10,20; search 10,30,20,999 with each algorithm; View | Find all existing keys, reject 999, preserve live order | Correct full records returned and final stored order remained 30,10,20 | PASS |
| Both sort menus, all keys | IDs 13,11,12,14 with names Zulu,Alpha,Alpha,Beta and traffic 3,1,2,1 | Ascending ID/name/severity; equal keys stable | ID order 11,12,13,14; name order 11,12,14,13; traffic order 11,14,12,13 in both menus | PASS |
| Empty Search & Sort; one record | All five center actions on empty storage; add ID25; both searches plus missing24 | Safe empty behavior and correct singleton search | Empty actions returned; both algorithms found 25; absent 24 rejected | PASS |
| Binary search after other sorts | Sort IDs13,31,22 by name and traffic; binary search each ID; View | Preparation sorts a separate copy by ID | All keys found; live name/traffic order unchanged | PASS |
| Exact statistics | Empty city, then 3 roads,2 facilities,3 units,3 utilities,4 requests with mixed states | Eleven correct actual totals | Totals in displayed order: 3,1,2,3,2,3,1,4,2,1,1; empty totals all zero | PASS |
| Matrix display, operations and input | Display/count initial graph; connect A-D; reject invalid districts/connection and B-B; disconnect A-D | Symmetric matrix, zero diagonal, accurate unique link counts | Initial matrix matched brief; counts 5,6,6,5; degrees 2,3,3,2 initially; every displayed matrix symmetric | PASS |
| Dynamic memory report | Empty city; add traffic scores 2,3,3; run report twice | No empty allocation; display real addresses and scores; release storage | Both nonempty reports displayed scores and 2 high roads; release and nullptr messages displayed | PASS |
| System Information and EOF | Information menu; separately close input at main menu | Project/concepts listed; EOF exits without spinning | CiviCore/C++/capacity information present; EOF exit message and code 0 | PASS |
| EOF during each management operation | Close input during Add and Update in all five modules | No incomplete-operation success message; safe termination | Ten interrupted cases exited 0 without claiming an incomplete add/update succeeded | PASS |

## Executed direct C++ groups

These tests inspect actual data arrays after module calls, in addition to checking printed output.

| Test case | Input | Expected output / behavior | Actual output / observation | Result |
|---|---|---|---|---|
| Manual search and stable bubble sort | 800 seeded randomized datasets, sizes 1..100; all three keys; empty arrays; IDs 1 and INT_MAX; explicit equal keys | Match independent stable-sort oracle; linear and binary indexes correct; misses return -1 | All oracle comparisons, stability checks and search boundaries passed | PASS |
| Connectivity networks and transactional edits | All 64 possible undirected graphs on 4 districts; symmetric add/remove; self-link rejection; EOF at every edit prompt | Correct degree/link counts; rejected or incomplete edits preserve matrix | All graphs matched independently calculated degrees/counts; diagonal remained zero; incomplete edits unchanged | PASS |
| Statistics from actual arrays | Empty, mixed, and 100-record arrays; unused tail slots deliberately populated | Only used slots count; all eleven totals correct | All totals matched expected values, including 100-road/high-traffic/full-array boundaries | PASS |
| Atomic Add/Update with EOF | Every field boundary of Add and Update in each management module; dedicated request status interrupted | Every record and count unchanged until complete field validation | All five arrays compared equal to pre-operation copies after interruption; no false success messages | PASS |
| Shared input boundaries | Whole-line errors, integer endpoints, zero capacity, empty/blank/control/81-byte text, trimmed 80-byte text, EOF | Reject malformed values; accept documented boundaries | Exact accepted values returned; EOF propagated once via InputClosed | PASS |
| Real allocation/deallocation and failure | Empty report; 25 reports with scores2,3,3; test allocator forces the next array allocation to fail | Zero empty allocation; one allocation and release per report; failure diagnostic without mutation | Probe observed exact allocation/release balance; pointer reset output; forced failure handled, no record changes or unmatched release | PASS |

The allocator override exists **only in the test executable**. It observes actual calls to `new[]` and `delete[]`; production sources contain no testing counters. Forced allocation failure checks error handling and does not replace real successful report processing.

## Requirement verification

- [x] Five management modules
- [x] Main dashboard
- [x] CRUD operations
- [x] Arrays
- [x] Pointers
- [x] Dynamic memory allocation
- [x] Linear Search
- [x] Binary Search
- [x] Sorting algorithm
- [x] Matrix implementation
- [x] City Statistics
- [x] Search & Sort Center
- [x] Big-O analysis
- [x] Input validation
- [x] Modular programming
- [x] README
- [x] System Architecture
- [x] Testing Report
- [x] Successful compilation
- [x] Successful execution

All explicit implementation requirements in the pasted master development brief are covered. The instructor's original PDF was not provided, so additional PDF-only requirements remain unverified.

## Known limitations and verification boundaries

Records and matrix edits last for one session, with a fixed capacity of 100 records per module. IDs are immutable positive integers and text fields accept at most 80 bytes. Name ordering is case-sensitive. Tables intentionally shorten long cells; Search displays the entire stored text. These are documented design choices, not incomplete menu actions.

The district matrix is a separate district-planning network, not automatically derived from Road locations, because roads have no district endpoints in the specified record structure.

Verification used the installed MSVC toolchain on Windows. Other compilers were not tested on this machine. AddressSanitizer runtime libraries are absent from this installation, so no sanitizer run is claimed. Debug runtime checks, exhaustive bounded matrix checks, array-capacity tests, independent source review, and actual report-allocation instrumentation were executed.
