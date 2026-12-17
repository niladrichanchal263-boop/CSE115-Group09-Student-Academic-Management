"""Automated smoke tests for the CSE115 Group 09 standalone build."""
import pathlib
import subprocess
import tempfile
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE = ROOT / "main.c"


def run(executable, data, cwd):
    return subprocess.run(
        [str(executable)], input=data, text=True, capture_output=True,
        cwd=cwd, timeout=10, check=True
    ).stdout


def main():
    with tempfile.TemporaryDirectory() as build_dir, tempfile.TemporaryDirectory() as work_dir:
        executable = pathlib.Path(build_dir) / "inventory_manager"
        subprocess.run(
            ["gcc", "-std=c11", "-Wall", "-Wextra", "-pedantic", str(SOURCE), "-o", str(executable)],
            check=True, capture_output=True, text=True, timeout=20
        )
        data = "\n".join([
            "1", "101", "Notebook", "Stationery", "80", "10", "3", "",
            "1", "101", "",
            "3", "101", "",
            "3", "999", "",
            "6", "101", "2", "2026-12-17", "",
            "6", "101", "99", "",
            "5", "101", "5", "",
            "4", "101", "4", "3", "",
            "8", "", "9", "", "10", "", "0", ""
        ]) + "\n"
        out = run(executable, data, work_dir)
        checks = {
            "add product": "Product added." in out,
            "duplicate ID rejected": "That product ID already exists." in out,
            "existing product search": "Notebook" in out,
            "missing product search": "Product not found." in out,
            "valid sale": "Sale #1 recorded. Total: 160.00. Remaining stock: 8" in out,
            "oversell rejected": "Not enough stock. Sale cancelled; stock unchanged." in out,
            "restock": "Restocked. New quantity: 13" in out,
            "sales summary": all(x in out for x in ("Transactions: 1", "Units sold: 2", "Recorded revenue: 160.00")),
            "low-stock report": "Low-at" in out and "Notebook" in out,
            "CSV files created": (pathlib.Path(work_dir) / "inventory.csv").exists() and (pathlib.Path(work_dir) / "sales.csv").exists(),
        }
        out2 = run(executable, "2\n\n7\n\n8\n\n0\n", work_dir)
        checks["save and reload"] = all(x in out2 for x in ("Loaded 1 product(s) and 1 sale(s).", "Notebook", "160.00"))
        out3 = run(executable, "1\n102\nPen, Blue\n0\n", work_dir)
        checks["comma in name rejected"] = "Invalid name. Do not leave it blank or use commas." in out3
        out4 = run(executable, "abc\n0\n", work_dir)
        checks["invalid numeric input"] = "Please enter a whole number from 0 to 10." in out4 and "Goodbye." in out4
        out5 = run(executable, "", work_dir)
        checks["EOF exits cleanly"] = "Input closed. Saving before exit." in out5 and "Goodbye." in out5
        for name, passed in checks.items():
            print(("PASS" if passed else "FAIL") + " - " + name)
        print(f"RESULT: {sum(checks.values())}/{len(checks)} checks passed")
        return 0 if all(checks.values()) else 1


if __name__ == "__main__":
    sys.exit(main())
