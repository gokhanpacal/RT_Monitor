"""Run with:  py -3.11 -m unittest discover -s tests -v"""
import csv
import math
import os
import sys
import tempfile
import time
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)

from rt_monitor.core.elf_parser import load_elf  # noqa: E402
from rt_monitor.core.probe import SimProbe  # noqa: E402
from rt_monitor.core.sampler import CSV_EXCEL_TR, Sampler, plan_reads  # noqa: E402

FIXTURES = os.path.join(ROOT, "tests", "fixtures")
ELF_FILES = ["sample_gcc7.elf", "sample_gcc14.elf"]

# Initial values from tests/fixtures/sample.c
EXPECTED = {
    "g_u8": 200,
    "g_i8": -100,
    "g_u16": 60000,
    "g_i16": -30000,
    "g_u32": 4000000000,
    "g_i32": -2000000000,
    "g_u64": 0x123456789ABCDEF0,
    "g_i64": -1234567890123,
    "g_f32": 3.14159,
    "g_f64": -2.718281828459045,
    "g_bool": 1,
    "g_mode": 2,
    "g_matrix[0][0]": 1,
    "g_matrix[0][1]": -2,
    "g_matrix[1][2]": -6,
    "g_motor.pid.kp": 1.5,
    "g_motor.pid.ki": 0.25,
    "g_motor.pid.kd": -0.125,
    "g_motor.pid.integral": -42,
    "g_motor.mode": 1,
    "g_motor.samples[3]": 40,
    "g_motor.flags.a": 5,
    "g_motor.flags.b": 17,
    "g_motor.flags.c": 1000,
    "g_motor.flags.d": -20,
    "g_motor.flags.e": 1,
    "g_motor.word": 0xA1B2C3D4,
    "g_motor.bytes[0]": 0xD4,
    "g_motor.bytes[3]": 0xA1,
    "g_motor.pos.x": -7,
    "g_motor.pos.y": 8,
    "g_bss_counter": 0,
    "s_file_static": 77,
    "tick::s_calls": 5,
}


class ElfParserTest(unittest.TestCase):
    def test_values_decode_from_elf_image(self):
        for name in ELF_FILES:
            path = os.path.join(FIXTURES, name)
            with self.subTest(elf=name):
                symbols = load_elf(path)
                probe = SimProbe(path)
                probe.open()
                for var_path, expected in EXPECTED.items():
                    node = symbols.find(var_path)
                    self.assertIsNotNone(node, var_path)
                    leaf = node.to_leaf()
                    self.assertIsNotNone(leaf, var_path)
                    value = leaf.decode(probe.read(leaf.address, leaf.read_size))
                    if isinstance(expected, float):
                        self.assertTrue(math.isclose(value, expected, rel_tol=1e-6), f"{var_path}: {value}")
                    else:
                        self.assertEqual(value, expected, var_path)

    def test_pointer_and_enum_names(self):
        path = os.path.join(FIXTURES, "sample_gcc14.elf")
        symbols = load_elf(path)
        probe = SimProbe(path)
        probe.open()
        ptr = symbols.find("g_ptr").to_leaf()
        self.assertEqual(ptr.decode(probe.read(ptr.address, 4)), symbols.find("g_bss_counter").address)
        mode = symbols.find("g_mode").to_leaf()
        self.assertEqual(mode.format(2), "MODE_FAULT (2)")

    def test_struct_nodes_are_not_leaves(self):
        symbols = load_elf(os.path.join(FIXTURES, "sample_gcc14.elf"))
        self.assertIsNone(symbols.find("g_motor").to_leaf())
        self.assertIsNone(symbols.find("g_motor.pid").to_leaf())
        self.assertIsNone(symbols.find("g_nope"))


class SamplerTest(unittest.TestCase):
    def test_plan_reads_merges_neighbours(self):
        symbols = load_elf(os.path.join(FIXTURES, "sample_gcc14.elf"))
        leaves = [symbols.find(p).to_leaf() for p in ("g_u8", "g_u32", "g_motor.pos.y")]
        blocks, placement = plan_reads(leaves, max_gap=32)
        self.assertEqual(len(blocks), 2)  # g_u8 + g_u32 together, g_motor.pos.y far away
        self.assertEqual(placement[0], (0, 0))
        self.assertEqual(placement[1], (0, 8))

    def test_sampler_writes_csv(self):
        path = os.path.join(FIXTURES, "sample_gcc14.elf")
        symbols = load_elf(path)
        paths = ["g_i16", "g_f32", "g_motor.flags.d", "tick::s_calls"]
        leaves = [symbols.find(p).to_leaf() for p in paths]
        with tempfile.TemporaryDirectory() as tmp:
            csv_path = os.path.join(tmp, "log.csv")
            sampler = Sampler(SimProbe(path), leaves, period_s=0.005, csv_path=csv_path)
            sampler.start()
            time.sleep(0.3)
            sampler.stop()
            self.assertEqual(sampler.state, "stopped", sampler.error)
            self.assertGreater(sampler.samples, 10)
            with open(csv_path, newline="", encoding="utf-8") as f:
                rows = list(csv.reader(f))
            self.assertEqual(rows[0], ["time_s"] + paths)
            self.assertEqual(len(rows) - 1, sampler.samples)
            self.assertEqual(rows[1][1:], ["-30000", "3.14159012", "-20", "5"])
            latest = sampler.latest()
            self.assertEqual([latest[0], latest[2], latest[3]], [-30000, -20, 5])
            self.assertAlmostEqual(latest[1], 3.14159, places=5)

    def test_excel_tr_format(self):
        path = os.path.join(FIXTURES, "sample_gcc14.elf")
        symbols = load_elf(path)
        leaves = [symbols.find("g_f64").to_leaf()]
        with tempfile.TemporaryDirectory() as tmp:
            csv_path = os.path.join(tmp, "log.csv")
            sampler = Sampler(SimProbe(path), leaves, 0.01, csv_path, csv_style=CSV_EXCEL_TR)
            sampler.start()
            time.sleep(0.1)
            sampler.stop()
            with open(csv_path, encoding="utf-8-sig") as f:
                lines = f.read().splitlines()
            self.assertEqual(lines[0], "time_s;g_f64")
            self.assertTrue(lines[1].endswith(";-2,718281828459045"), lines[1])

    def test_probe_failure_is_reported(self):
        symbols = load_elf(os.path.join(FIXTURES, "sample_gcc14.elf"))

        class BrokenProbe:
            def open(self):
                pass

            def read(self, address, size):
                raise OSError("USB kesildi")

            def close(self):
                pass

        with tempfile.TemporaryDirectory() as tmp:
            sampler = Sampler(BrokenProbe(), [symbols.find("g_u8").to_leaf()], 0.001, os.path.join(tmp, "x.csv"))
            sampler.start()
            deadline = time.time() + 3
            while sampler.active and time.time() < deadline:
                time.sleep(0.01)
            self.assertEqual(sampler.state, "error")
            self.assertIn("USB kesildi", sampler.error)



if __name__ == "__main__":
    unittest.main()
