# CiviCore: Smart City Infrastructure Management System

A C++ console program for managing roads, public facilities, emergency units, utilities, and citizen requests.

**Records are kept only while the program is open. Closing it removes all entered records.**

## 1. Open the program

If you downloaded the Windows release ZIP, extract it first and double-click **civicore.exe** inside the extracted folder.

If you are using the project folder and the program has already been built:

1. Open the **Smart City Infrastructure System** project folder.
2. Open the **build** folder.
3. Double-click **civicore.exe**.

If that file is missing, or you changed the C++ code, build the program using the steps below.
The GitHub source download does not include the `build` folder; building creates it.

## 2. Build the program

You need a C++17 compiler, such as Microsoft C++ Build Tools, GCC, or Clang.

Open **PowerShell in the project folder**, then run these commands one at a time:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
.\build\civicore.exe
```

Wait for the build to finish before running the last command. Building creates the program; the last command opens it.

Next time, you can open `build\civicore.exe` directly. Rebuild after changing any C++ source or header file.

## 3. Use the menus

Type the number beside an option and press **Enter**.

| Number | What you can do |
| --- | --- |
| 1 | Add, view, update, delete, search, or sort roads |
| 2 | Manage public facilities |
| 3 | Manage emergency units |
| 4 | Manage utilities |
| 5 | Manage citizen requests and change their status |
| 6 | View city statistics, the district matrix, or the traffic memory report |
| 7 | Search roads using Linear or Binary Search, or sort roads |
| 8 | Read system information |
| 0 | Exit the program |

Inside a module, **0 goes back to the previous menu**. After an action, the module menu appears again.

## 4. Try adding your first road

1. At the main menu, enter **1** for Road & Transportation Management.
2. Enter **1** for Add Road.
3. Enter these sample values when asked:

   | Field | Enter |
   | --- | --- |
   | Road ID | `101` |
   | Road name | `Main Road` |
   | Location | `Central District` |
   | Traffic level | `1` for Low |
   | Road condition | `1` for Good |

4. When the road menu returns, enter **2** to view the road.
5. Enter **0** to return to the main menu.

To try the extra demonstrations, enter **6** at the main menu. Then enter **1** for the district connectivity matrix or **2** for the traffic memory report. The traffic report needs at least one road.

## Important reminders

- Start by adding records; the five management modules begin empty.
- Use positive whole numbers for IDs. Each ID must be unique within its module.
- Choose a numbered option for fields such as type, traffic, priority, and status.
- Updating a record asks for all its details again, except its ID.
- Deleting a record removes it immediately.
- Each module holds up to **100 records**. Text fields allow up to **80 bytes** (80 basic English characters). Facility capacity can be **0 or greater**.
- If an entry is invalid, read the message and try again.
- Use **Search** to read full details if a table shortens a long name or location.

## Project files and technical details

| File or folder | Purpose |
| --- | --- |
| `build.ps1` | Builds the program |
| `build/civicore.exe` | The program you open |
| `src/` | C++ source files; start with `main.cpp` |
| `include/` | Shared structures and function declarations |
| `tests/` | Automated tests |
| `docs/` | Technical explanations and test results |

For technical information, see [System Architecture](docs/System_Architecture.md), [Big-O Analysis](docs/BigO_Analysis.md), and [Test Report](docs/Test_Report.md). The test report also explains how to run the tests.

The application uses standard C++17 libraries only. Python is needed only if you want to run the optional console tests.

See [Release Notes](docs/Release_Notes.md) for the release contents and verification results.
