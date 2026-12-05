"""Repeatable black-box CiviCore tests; Python standard library only.

Usage: python tests/test_console.py [path/to/civicore.exe]
Every process has a timeout, and real input/output plus test outcomes are saved
under build/. A nonzero exit means at least one assertion failed.
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import time
import unittest

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / "build" / "civicore.exe"
ARTIFACTS = ROOT / "build"

# Field order and one-based enum ranges are the public console contract.
MODULES = {
    1: {"label": "road", "fields": ["name", "location", 3, 4]},
    2: {"label": "facility", "fields": ["name", 5, "location", "capacity", 3]},
    3: {"label": "emergency", "fields": [4, "location", 2, 3]},
    4: {"label": "utility", "fields": [4, "area", 3, 4]},
    5: {"label": "request", "fields": ["requester", 5, "location", 4, 3]},
}
ENUM_LABELS = {
    1: [("Low", "Moderate", "High"), ("Good", "Fair", "Poor", "Under Maintenance")],
    2: [("School", "Hospital", "Park", "Government Office", "Evacuation Center"),
        ("Operational", "Under Maintenance", "Closed")],
    3: [("Ambulance", "Fire Station", "Police Station", "Emergency Response Unit"),
        ("Available", "Unavailable"), ("Standby", "Responding", "Maintenance")],
    4: [("Water", "Electricity", "Waste Management", "Other"),
        ("Operational", "Interrupted", "Under Maintenance"),
        ("Low", "Moderate", "High", "Critical")],
    5: [("Road Damage", "Water Interruption", "Electricity Problem", "Waste Collection", "Other"),
        ("Low", "Medium", "High", "Critical"), ("Pending", "In Progress", "Resolved")],
}


def record(menu, ident, marker, variation=0):
    values = []
    for field in MODULES[menu]["fields"]:
        if isinstance(field, int):
            values.append(1 + variation % field)
        elif field == "capacity":
            values.append(variation)
        else:
            values.append(f"{marker} {field}")
    return [ident, *values]


def rows(output):
    """Read table rows and full labeled Search records, excluding menus."""
    result = []
    lines = output.splitlines()
    for index, line in enumerate(lines):
        match = re.match(r"^\s*\|?\s*(\d+)(?:\s*\||\s{2,})", line)
        if match:
            result.append((int(match.group(1)), line))
            continue
        detail = re.search(r"(?:Road )?ID:\s*(\d+)\s*$", line)
        if detail:
            result.append((int(detail.group(1)), "\n".join(lines[index:index + 7])))
    return result


class ConsoleTests(unittest.TestCase):
    def run_console(self, lines, *, timeout=8):
        text = "\n".join(str(value) for value in lines) + "\n"
        started = time.monotonic()
        output = ""
        error = ""
        exit_code = None
        try:
            process = subprocess.run([str(EXE)], input=text, text=True,
                                     capture_output=True, timeout=timeout,
                                     encoding="utf-8", errors="replace")
            output, error, exit_code = process.stdout, process.stderr, process.returncode
        except (OSError, subprocess.TimeoutExpired) as exc:
            error = str(exc)
            if isinstance(exc, subprocess.TimeoutExpired):
                output = exc.stdout or ""
                if isinstance(output, bytes):
                    output = output.decode("utf-8", errors="replace")
            self.fail(f"Could not complete console process: {error}")
        finally:
            folder = ARTIFACTS / "test_transcripts"
            folder.mkdir(parents=True, exist_ok=True)
            index = getattr(self, "_invocation", 0) + 1
            self._invocation = index
            (folder / f"{self._testMethodName}_{index:02d}.txt").write_text(
                f"EXECUTABLE: {EXE}\nEXIT: {exit_code}\n"
                f"SECONDS: {time.monotonic() - started:.6f}\n"
                f"=== INPUT ===\n{text}=== STDOUT ===\n{output}\n=== STDERR ===\n{error}\n",
                encoding="utf-8")
        self.assertEqual(exit_code, 0, error or output[-2000:])
        self.assertFalse(error.strip(), error)
        return output

    def test_main_menu_and_exit(self):
        output = self.run_console([0])
        self.assertIn("CiviCore", output)
        for label in ("Road", "Facilit", "Emergency", "Utilit", "Request", "Statistic"):
            self.assertIn(label.lower(), output.lower())

    def test_empty_crud_menus(self):
        for menu in range(1, 6):
            with self.subTest(menu=menu):
                output = self.run_console([menu, 2, 3, 4, 5, 0, 0])
                self.assertRegex(output.lower(), r"no .*?(record|road|facilit|unit|utilit|request)|empty")
                self.assertFalse(rows(output))

    def test_all_crud_round_trips(self):
        for menu in MODULES:
            with self.subTest(menu=menu):
                output = self.run_console([menu, 1, *record(menu, 17, "Before"), 2,
                                           3, 17, *record(menu, 17, "After", 1)[1:],
                                           2, 5, 17, 4, 17, 2, 0, 0])
                actual = rows(output)
                self.assertEqual([ident for ident, _ in actual], [17, 17, 17])
                self.assertIn("Before", actual[0][1])
                self.assertIn("After", actual[1][1])
                self.assertIn("After", actual[2][1])
                self.assertRegex(output.lower(), r"delet|remov")
                self.assertRegex(output.lower(), r"no .*?(record|road|facilit|unit|utilit|request)|empty")

    def test_duplicates_missing_ids_and_shifted_deletions(self):
        for menu in MODULES:
            with self.subTest(menu=menu):
                output = self.run_console([
                    menu, 1, *record(menu, 10, "First"),
                    1, *record(menu, 20, "Middle"),
                    1, *record(menu, 30, "Last"),
                    1, 20, 3, 999, 4, 999, 5, 999,
                    4, 20, 5, 30, 2, 0, 0])
                self.assertRegex(output.lower(), r"duplicate|already exists|already in use")
                self.assertGreaterEqual(len(re.findall(r"not found|does not exist|no .*?found",
                                                      output.lower())), 3)
                self.assertEqual([ident for ident, _ in rows(output)], [30, 10, 30])

    def test_every_enum_value_is_accepted(self):
        for menu, spec in MODULES.items():
            with self.subTest(menu=menu):
                count = max(field for field in spec["fields"] if isinstance(field, int))
                script = [menu]
                for index in range(count):
                    script += [1, *record(menu, index + 1, f"Enum{index + 1}", index)]
                script += [2]
                for ident in range(1, count + 1):
                    script += [5, ident]
                output = self.run_console([*script, 0, 0])
                actual = rows(output)
                self.assertEqual([ident for ident, _ in actual], list(range(1, count + 1)) * 2)
                for index, (_, line) in enumerate(actual[count:], 1):
                    self.assertIn(f"Enum{index}", line)
                    for labels in ENUM_LABELS[menu]:
                        self.assertIn(labels[(index - 1) % len(labels)], line)
                self.assertNotRegex(output.lower(), r"invalid|out of range")

    def test_all_five_capacity_boundaries_and_slot_reuse(self):
        for menu in MODULES:
            with self.subTest(menu=menu):
                script = [menu]
                for ident in range(1, 101):
                    script += [1, *record(menu, ident, f"Cap{ident}")]
                # Full add must return before reading even an ID.
                script += [1, 4, 50, 1, *record(menu, 1001, "Reclaimed"), 1, 2, 0, 0]
                output = self.run_console(script, timeout=15)
                actual = rows(output)
                self.assertEqual([ident for ident, _ in actual],
                                 [ident for ident in range(1, 101) if ident != 50] + [1001])
                self.assertEqual(len(actual), 100)
                self.assertGreaterEqual(len(re.findall(r"full|capacity .*?reach|maximum .*?reach",
                                                      output.lower())), 2)

    def test_invalid_main_menu_and_entire_line_numbers(self):
        output = self.run_console(["", "abc", "1x", "2.5", -1, 9,
                                   "2147483648", "-2147483649", 0])
        self.assertGreaterEqual(len(re.findall(r"invalid|enter|between|range", output.lower())), 8)
        self.assertFalse(rows(output))

    def test_invalid_ids_text_length_and_road_ranges(self):
        output = self.run_console([1, 1, 0, -1, "x", "12x", "2147483648", 17,
                                   "", "   ", "X" * 81, "N" * 80,
                                   "Capital Center", 0, 4, "x", 3, 0, 5, 4, 5, 17, 0, 0])
        actual = rows(output)
        self.assertEqual(len(actual), 1)
        self.assertEqual(actual[0][0], 17)
        self.assertIn("N" * 80, actual[0][1])
        self.assertIn("Capital Center", actual[0][1])
        self.assertIn("High", actual[0][1])
        self.assertIn("Under Maintenance", actual[0][1])
        self.assertNotIn("X" * 81, actual[0][1])

    def test_invalid_ranges_in_every_module(self):
        for menu, spec in MODULES.items():
            with self.subTest(menu=menu):
                script = [menu, 1, 1]
                for field in spec["fields"]:
                    if isinstance(field, int):
                        script += [0, field + 1, "bad", 1]
                    elif field == "capacity":
                        script += [-1, "2147483648", 0]
                    else:
                        script += ["", " 	 ", "Range " + field]
                output = self.run_console([*script, 2, 0, 0])
                actual = rows(output)
                self.assertEqual([ident for ident, _ in actual], [1])
                self.assertIn("Range", actual[0][1])

    def test_request_dedicated_status_changes(self):
        output = self.run_console([5, 6, 1, *record(5, 7, "StatusOwner"),
                                   6, 999, 6, 7, 0, 4, 2, 2, 6, 7, 3, 2, 0, 0])
        actual = rows(output)
        self.assertEqual([ident for ident, _ in actual], [7, 7])
        self.assertRegex(actual[0][1], r"In Progress|In-Progress|In progress")
        self.assertIn("Resolved", actual[1][1])

    def test_searches_cover_first_last_middle_missing_and_copy(self):
        setup = [1]
        for ident in (30, 10, 20):
            setup += [1, ident, f"Road{ident}", "SearchDistrict", 1, 1]
        for search_choice in (1, 2):
            with self.subTest(search=search_choice):
                script = [*setup, 0, 7]
                for ident in (10, 30, 20, 999):
                    script += [search_choice, ident]
                output = self.run_console([*script, 0, 1, 2, 0, 0])
                self.assertEqual([ident for ident, _ in rows(output)], [10, 30, 20, 30, 10, 20])
                self.assertRegex(output.lower(), r"not found|no .*?found")

    def test_both_sort_menus_and_stable_equal_keys(self):
        records = [(13, "Zulu", 3), (11, "Alpha", 1),
                   (12, "Alpha", 2), (14, "Beta", 1)]
        expected = {1: [11, 12, 13, 14], 2: [11, 12, 14, 13], 3: [11, 14, 12, 13]}
        for menu_kind in ("roads", "global"):
            for field in (1, 2, 3):
                with self.subTest(menu=menu_kind, field=field):
                    setup = [1]
                    for ident, name, traffic in records:
                        setup += [1, ident, name, "SortDistrict", traffic, 1]
                    if menu_kind == "roads":
                        script = [*setup, 6, field, 0, 2, 0, 0]
                    else:
                        script = [*setup, 0, 7, field + 2, 0, 1, 2, 0, 0]
                    output = self.run_console(script)
                    # A sort implementation may display the sorted table itself.
                    actual = [ident for ident, _ in rows(output)]
                    self.assertGreaterEqual(len(actual), 4)
                    self.assertEqual(actual[-4:], expected[field])

    def test_empty_search_sort_and_single_record_search(self):
        output = self.run_console([7, 1, 2, 3, 4, 5, 0, 1,
                                   1, 25, "Solo", "One", 1, 1, 0,
                                   7, 1, 25, 2, 25, 2, 24, 0, 0])
        self.assertEqual([ident for ident, _ in rows(output)], [25, 25])

    def test_binary_search_after_non_id_sorts_preserves_storage(self):
        for sort_choice, expected in ((4, [31, 22, 13]), (5, [22, 13, 31])):
            with self.subTest(sort=sort_choice):
                output = self.run_console([1,
                    1, 13, "Zulu", "C", 2, 1,
                    1, 31, "Alpha", "A", 3, 1,
                    1, 22, "Beta", "B", 1, 1, 0,
                    7, sort_choice, 2, 13, 2, 31, 2, 22, 0, 1, 2, 0, 0])
                actual = [ident for ident, _ in rows(output)]
                self.assertEqual(actual[-6:], [13, 31, 22, *expected])

    def test_exact_empty_and_mixed_statistics(self):
        labels = ["Total Roads", "High Traffic Roads", "Public Facilities", "Emergency Units",
                  "Available Emergency Units", "Total Utilities", "Operational Utilities",
                  "Total Citizen Requests", "Pending Requests", "In Progress Requests",
                  "Resolved Requests"]
        empty = self.run_console([6, 0, 0])
        for label in labels:
            self.assertRegex(empty, rf"(?m)^{re.escape(label)}: 0$")
        script = []
        for menu, count in ((1, 3), (2, 2), (3, 3), (4, 3), (5, 4)):
            script += [menu]
            for index in range(count):
                script += [1, *record(menu, index + 1, f"Stats{index}", index)]
            script += [0]
        output = self.run_console([*script, 6, 0, 0])
        for label, expected in zip(labels, (3, 1, 2, 3, 2, 3, 1, 4, 2, 1, 1)):
            self.assertRegex(output, rf"(?m)^{re.escape(label)}: {expected}$")

    def test_connectivity_matrix_counts_symmetry_and_validation(self):
        output = self.run_console([6, 1, 2,
            1, 0, 5, 1, 0, 5, 4, 2, -1, 1, 2,
            1, 2, 2, 2,
            1, 1, 4, 0, 2, 0, 0, 0])
        matrices = []
        current = []
        for line in output.splitlines():
            match = re.match(r"^ ([ABCD])\s+([01])\s+([01])\s+([01])\s+([01])\s*$", line)
            if match:
                current.append([int(value) for value in match.groups()[1:]])
                if len(current) == 4:
                    matrices.append(current)
                    current = []
        self.assertTrue(matrices, output)
        self.assertEqual(matrices[0], [[0, 1, 1, 0], [1, 0, 1, 1],
                                       [1, 1, 0, 1], [0, 1, 1, 0]])
        self.assertEqual(matrices[-1], matrices[0])
        self.assertTrue(any(matrix[0][3] == 1 for matrix in matrices))
        for matrix in matrices:
            for row in range(4):
                self.assertEqual(matrix[row][row], 0)
                for column in range(4):
                    self.assertEqual(matrix[row][column], matrix[column][row])
        counts = re.findall(r"Total unique road links: (\d+)", output)
        self.assertEqual(counts, ["5", "6", "6", "5"])
        self.assertIn("District A - Central: 2 connection(s)", output)
        self.assertIn("District B - North: 3 connection(s)", output)
        self.assertIn("District C - East: 3 connection(s)", output)
        self.assertIn("District D - South: 2 connection(s)", output)
        self.assertIn("itself", output)

    def test_dynamic_traffic_report_and_memory_release(self):
        empty = self.run_console([6, 2, 0, 0])
        self.assertIn("Nothing to allocate", empty)
        self.assertNotIn("Allocated array address", empty)
        output = self.run_console([1,
            1, 91, "First", "A", 2, 1,
            1, 92, "Second", "B", 3, 1,
            1, 93, "Third", "C", 3, 1, 0,
            6, 2, 2, 0, 0])
        self.assertEqual(output.count("Allocated 3 traffic scores using new[]."), 2)
        self.assertEqual(output.count("Dereferenced first score (*trafficData): 2"), 2)
        for ident, score in ((91, 2), (92, 3), (93, 3)):
            self.assertEqual(len(re.findall(rf"Road ID {ident}: score {score} at ", output)), 2)
        self.assertEqual(output.count("Memory released with delete[]. Pointer reset to nullptr: yes"), 2)
        self.assertRegex(output, r"Allocated array address \(trafficData\): (?:0x)?[0-9A-Fa-f]+")

    def test_system_information_and_eof_at_main(self):
        output = self.run_console([8, 0])
        for term in ("CiviCore", "C++", "100"):
            self.assertIn(term, output)
        closed = self.run_console([])
        self.assertIn("Input closed", closed)

    def test_eof_does_not_report_incomplete_add_or_update_success(self):
        for menu in MODULES:
            for operation in ("add", "update"):
                with self.subTest(menu=menu, operation=operation):
                    if operation == "add":
                        script = [menu, 1, 17]
                    else:
                        script = [menu, 1, *record(menu, 17, "Existing"), 3, 17]
                    output = self.run_console(script)
                    successes = re.findall(r"(?:record |road |facility |unit |utility |request )?"
                                           r"(?:added|created|updated) successfully", output.lower())
                    self.assertEqual(len(successes), 0 if operation == "add" else 1)
                    self.assertRegex(output.lower(), r"closed|end of input|eof|goodbye|exit")


class RecordingResult(unittest.TextTestResult):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.records = []

    def addSuccess(self, test):
        super().addSuccess(test)
        self.records.append({"test": test.id(), "status": "PASS"})

    def addFailure(self, test, err):
        super().addFailure(test, err)
        self.records.append({"test": test.id(), "status": "FAIL",
                             "detail": self._exc_info_to_string(err, test)})

    def addError(self, test, err):
        super().addError(test, err)
        self.records.append({"test": test.id(), "status": "ERROR",
                             "detail": self._exc_info_to_string(err, test)})

    def addSubTest(self, test, subtest, err):
        super().addSubTest(test, subtest, err)
        self.records.append({"test": str(subtest), "status": "PASS" if err is None else "FAIL",
                             **({"detail": self._exc_info_to_string(err, test)} if err else {})})


def main():
    global EXE
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", nargs="?", default=str(EXE))
    parser.add_argument("--match", help="Run test names containing this substring")
    args = parser.parse_args()
    EXE = Path(args.executable).resolve()
    names = unittest.defaultTestLoader.getTestCaseNames(ConsoleTests)
    suite = unittest.TestSuite(ConsoleTests(name) for name in names
                               if not args.match or args.match in name)
    started = time.monotonic()
    result = unittest.TextTestRunner(verbosity=2, resultclass=RecordingResult).run(suite)
    ARTIFACTS.mkdir(parents=True, exist_ok=True)
    (ARTIFACTS / "test_results.json").write_text(json.dumps({
        "executable": str(EXE), "tests_run": result.testsRun,
        "successful": result.wasSuccessful(), "elapsed_seconds": time.monotonic() - started,
        "failures": len(result.failures), "errors": len(result.errors),
        "results": result.records,
    }, indent=2), encoding="utf-8")
    return 0 if result.wasSuccessful() else 1


if __name__ == "__main__":
    sys.exit(main())
