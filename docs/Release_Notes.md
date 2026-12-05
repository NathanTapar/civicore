# CiviCore release notes

Prepared December 3, 2026.

## Included features

- Complete road, facility, emergency unit, utility, and citizen request management.
- City statistics, district connectivity matrix, and traffic memory report.
- Manual Linear Search, Binary Search, and stable Bubble Sort.
- Input validation, unique IDs, and up to 100 records per management module.

## Download contents

| Package | Contents | How to use |
| --- | --- | --- |
| `CiviCore-source.zip` | C++ source, headers, build script, tests, README, and technical documentation | Extract, open PowerShell in the extracted project folder, and follow README.md |
| `CiviCore-Windows-x64.zip` | Windows x64 executable and a short usage guide | Extract and double-click civicore.exe |
| `SHA256SUMS.txt` | SHA-256 checksums for both ZIP files | Compare with `Get-FileHash -Algorithm SHA256 <file>` in PowerShell |

The source package excludes executables, compiler outputs, IDE settings, test transcripts, caches, and development planning notes. The local `build/civicore.exe` remains available for running the application; generated build and release folders are excluded by `.gitignore`.

## Verification

The application was rebuilt with Microsoft C++ in C++17 mode using strict warnings. All 19 console test methods and six direct C++ test groups passed, including 205,889 assertions. See [Test Report](Test_Report.md) for test cases, reproduction commands, and verification boundaries.

## Usage limits

Records and matrix edits last for one session. There is no save/load feature. Each management module holds up to 100 records. IDs are positive whole numbers and remain unchanged during updates. The district matrix is managed separately from road records.

## GitHub handoff

The folder is prepared for a new GitHub repository. No repository URL is configured, and no commit, tag, push, or public release was created as part of cleanup. Upload the two prepared ZIPs and checksum file as release assets when publishing.
