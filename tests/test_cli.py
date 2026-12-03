"""Integration checks for the split comparison CLI using synthetic input."""

import subprocess
import tempfile
import unittest
from pathlib import Path

SOURCE = Path(__file__).resolve().parents[1] / "SplitsCompare.c"


class SplitComparisonTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build_dir = tempfile.TemporaryDirectory()
        cls.binary = Path(cls.build_dir.name) / "splitscompare"
        subprocess.run(
            ["gcc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", str(SOURCE), "-o", str(cls.binary)],
            check=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.build_dir.cleanup()

    def run_cli(self, data):
        return subprocess.run(
            [str(self.binary)], input=data, text=True, capture_output=True, timeout=5
        )

    def test_valid_cumulative_times(self):
        result = self.run_cli("100\n50\n0.28.50\n0.57.00\n0.29.00\n0.58.20\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("Split 1: 28.50", result.stdout)
        self.assertIn("Split 2: 58.20", result.stdout)
        self.assertIn("+28.50 seconds", result.stdout)
        self.assertIn("+29.20 seconds", result.stdout)

    def test_retries_malformed_and_decreasing_times(self):
        result = self.run_cli("100\n50\n0.28.50junk\n28.50\n0.28.50\n0.25.00\n0.57.00\n0.60.00\n0.29.00\n0.58.00\n")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout.count("Invalid time."), 4)
        self.assertIn("Split 2: 57.00", result.stdout)

    def test_accepts_surrounding_blanks_and_crlf(self):
        result = self.run_cli(" 100 \r\n50\r\n\t0.28.50 \r\n0.57.00\r\n0.29.00\n0.58.20\n")
        self.assertEqual(result.returncode, 0)
        self.assertNotIn("Invalid time.", result.stdout)
        self.assertIn("Split 2: 58.20", result.stdout)

    def test_rejects_long_line_without_accepting_its_remainder(self):
        result = self.run_cli("50\n50\n" + "9" * 80 + "0.28.50\n0.28.50\n0.29.00\n")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout.count("Invalid time."), 1)
        self.assertIn("Split 1: 28.50", result.stdout)

    def test_embedded_nul_does_not_consume_the_next_answer(self):
        result = self.run_cli("50\n50\n0.28.50\x00junk\n0.28.50\n0.29.00\n")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout.count("Invalid time."), 1)
        self.assertIn("Split 1: 28.50", result.stdout)

    def test_incomplete_input_fails_without_results(self):
        result = self.run_cli("50\n50\nwrong\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Input ended", result.stderr)
        self.assertNotIn("---- Split Times ----", result.stdout)

    def test_distance_and_count_boundaries(self):
        for data in ("0\n", "51\n50\n", "61\n1\n", "50junk\n", "50\n0\n"):
            with self.subTest(data=data):
                result = self.run_cli(data)
                self.assertNotEqual(result.returncode, 0)
                self.assertNotIn("----- Event 1 -----", result.stdout)
        sixty = "60\n1\n" + "".join(f"{i // 60}.{i % 60:02d}.00\n" for i in range(1, 61)) * 2
        result = self.run_cli(sixty)
        self.assertEqual(result.returncode, 0)
        self.assertIn("Split 60: 60.00", result.stdout)


if __name__ == "__main__":
    unittest.main()
