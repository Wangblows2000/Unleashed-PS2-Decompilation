"""Tests for tools/scripts/mwmatch.py and the match_function.py pipeline.

Run: python3 -m unittest discover -s tests -v

Two groups:
  * RuleTests: synthetic inputs, no game files or compilers needed. Each normalisation rule and each
    result category is exercised directly.
  * RegressionTests: compile real sources with mwccps2 and compare against orig/SLUS_218.46. Skipped
    (not passed) when orig/ or tools/local/ are absent. These pin the project's verified matches.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools" / "scripts"))
import mwmatch as M  # noqa: E402
from mwmatch import Reloc, CompiledFunction  # noqa: E402

ADDR = 0x00300000


def words(*ws: int) -> bytes:
    return struct.pack(f"<{len(ws)}I", *ws)


def cf(code: bytes, *relocs: tuple[int, int, str]) -> CompiledFunction:
    return CompiledFunction("f", code, [Reloc(o, t, s) for o, t, s in relocs])


JR_RA, NOP = 0x03E00008, 0x00000000


class RuleTests(unittest.TestCase):
    def test_exact(self):
        b = words(0x24020001, JR_RA, NOP)
        r = M.compare(b, cf(b), ADDR)
        self.assertEqual(r.category, M.EXACT)
        self.assertTrue(r.is_match)

    def test_size_differs_is_mismatch(self):
        r = M.compare(words(JR_RA, NOP), cf(words(JR_RA, NOP, NOP)), ADDR)
        self.assertEqual(r.category, M.MISMATCH)
        self.assertFalse(r.is_match)

    def test_unrelocated_difference_is_mismatch(self):
        r = M.compare(words(0x24020001, JR_RA, NOP), cf(words(0x24020002, JR_RA, NOP)), ADDR)
        self.assertEqual(r.category, M.MISMATCH)
        self.assertIn("differs, no relocation", r.word_diffs[0].verdict)

    def test_r26_call_verified_by_name(self):
        # jal 0x006FF170 in original; object has jal 0 + R_MIPS_26 against func_006FF170
        orig = words(0x0C000000 | (0x006FF170 >> 2), NOP, JR_RA, NOP)
        comp = cf(words(0x0C000000, NOP, JR_RA, NOP), (0, M.R_MIPS_26, "func_006FF170"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.NORMALIZED)
        self.assertTrue(r.symbols_verified)
        self.assertTrue(r.is_match)
        self.assertEqual(r.symbols["func_006FF170"], 0x006FF170)

    def test_r26_wrong_target_is_mismatch(self):
        orig = words(0x0C000000 | (0x006FF170 >> 2), NOP, JR_RA, NOP)
        comp = cf(words(0x0C000000, NOP, JR_RA, NOP), (0, M.R_MIPS_26, "func_006FF190"))
        self.assertEqual(M.compare(orig, comp, ADDR).category, M.MISMATCH)

    def test_r26_unnamed_symbol_is_normalized_but_unverified(self):
        orig = words(0x0C000000 | (0x006FF170 >> 2), NOP, JR_RA, NOP)
        comp = cf(words(0x0C000000, NOP, JR_RA, NOP), (0, M.R_MIPS_26, "helper"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.NORMALIZED)
        self.assertFalse(r.symbols_verified)
        self.assertFalse(r.is_match)
        self.assertEqual(r.unverified_symbols, ["helper"])

    def test_symbol_map_verifies_named_symbol(self):
        orig = words(0x0C000000 | (0x006FF170 >> 2), NOP, JR_RA, NOP)
        comp = cf(words(0x0C000000, NOP, JR_RA, NOP), (0, M.R_MIPS_26, "helper"))
        r = M.compare(orig, comp, ADDR, {"helper": 0x006FF170})
        self.assertTrue(r.is_match)

    def test_reloc_word_differing_outside_field_is_mismatch(self):
        # jal vs j (opcode bits differ) on a relocated word
        orig = words(0x08000000 | (0x006FF170 >> 2), NOP)
        comp = cf(words(0x0C000000, NOP), (0, M.R_MIPS_26, "func_006FF170"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.MISMATCH)
        self.assertEqual(r.word_diffs[0].verdict, "differs outside relocated field")

    def test_inconsistent_symbol_is_mismatch(self):
        orig = words(0x0C000000 | (0x00100000 >> 2), NOP, 0x0C000000 | (0x00100010 >> 2), NOP)
        comp = cf(words(0x0C000000, NOP, 0x0C000000, NOP), (0, M.R_MIPS_26, "g"), (8, M.R_MIPS_26, "g"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.MISMATCH)
        self.assertTrue(any("inconsistent symbol" in x for x in r.reasons))

    def test_hi_lo_pair_with_negative_lo_and_interleaving(self):
        # a = 0x0084A2C0 -> lui 0x85, addiu -0x5D40 ; b = 0x00850DA8 -> lui 0x85, addiu 0x0DA8
        orig = words(0x3C020085, 0x3C030085, 0x2442A2C0, 0x24630DA8, JR_RA, NOP)
        comp = cf(words(0x3C020000, 0x3C030000, 0x24420000, 0x24630000, JR_RA, NOP),
                  (0, M.R_MIPS_HI16, "D_0084A2C0"), (4, M.R_MIPS_HI16, "D_00850DA8"),
                  (8, M.R_MIPS_LO16, "D_0084A2C0"), (12, M.R_MIPS_LO16, "D_00850DA8"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.NORMALIZED)
        self.assertTrue(r.is_match)
        self.assertEqual(r.symbols, {"D_0084A2C0": 0x0084A2C0, "D_00850DA8": 0x00850DA8})

    def test_hi_lo_addend_in_object(self):
        # object references sym+8 (field holds the addend): S = orig - AHL
        orig = words(0x3C020085, 0x24420DB0, JR_RA, NOP)              # 0x00850DB0
        comp = cf(words(0x3C020000, 0x24420008, JR_RA, NOP),
                  (0, M.R_MIPS_HI16, "D_00850DA8"), (4, M.R_MIPS_LO16, "D_00850DA8"))
        self.assertTrue(M.compare(orig, comp, ADDR).is_match)

    def test_hi16_without_lo16_is_insufficient(self):
        orig = words(0x3C020085, JR_RA, NOP)
        comp = cf(words(0x3C020000, JR_RA, NOP), (0, M.R_MIPS_HI16, "D_00850DA8"))
        self.assertEqual(M.compare(orig, comp, ADDR).category, M.INSUFFICIENT)

    def test_gprel16(self):
        # lw $v0, -0x7FF0($gp) in original -> address GP - 0x7FF0
        orig = words(0x8F828010, JR_RA, NOP)
        comp = cf(words(0x8F820000, JR_RA, NOP), (0, M.R_MIPS_GPREL16, f"D_{M.GP_VALUE - 0x7FF0:08X}"))
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.NORMALIZED)
        self.assertTrue(r.is_match)

    def test_r32(self):
        orig = words(0x00850DA8)
        comp = cf(words(0), (0, M.R_MIPS_32, "D_00850DA8"))
        self.assertTrue(M.compare(orig, comp, ADDR).is_match)

    def test_unsupported_relocation_type(self):
        orig = words(0x3C020085, JR_RA, NOP)
        comp = cf(words(0x3C020000, JR_RA, NOP), (0, 37, "x"))     # R_MIPS_JALR: not modelled
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.UNSUPPORTED)
        self.assertFalse(r.is_match)

    def _jtbl_case(self, table_words, const=b"\x00\x00\x80\x3f"):
        # lui at,%hi(@1); lw at,%lo(@1)(at); jr at; nop  + table @1 at 0x00500000 with 2 entries
        orig = words(0x3C010050, 0x8C210000, 0x00200008, NOP, JR_RA, NOP)
        comp = CompiledFunction("f", words(0x3C010000, 0x8C210000, 0x00200008, NOP, JR_RA, NOP),
                                [Reloc(0, M.R_MIPS_HI16, "@1"), Reloc(4, M.R_MIPS_LO16, "@1")],
                                0, "<.text>",
                                {"@1": M.LocalSection(".rodata:@1", words(0x10, 0x14) + const,
                                                      [(0, "f", 0x10), (4, "f", 0x14)])})
        mem = struct.pack("<2I", *table_words) + b"\x00\x00\x80\x3f"
        return M.compare(orig, comp, ADDR, {}, read_mem=lambda a, n: mem[a - 0x00500000:a - 0x00500000 + n])

    def test_r7_jump_table_verified(self):
        r = self._jtbl_case((ADDR + 0x10, ADDR + 0x14))
        self.assertTrue(r.is_match, r.reasons)
        self.assertTrue(any(x.startswith("R7 ") for x in r.reasons))

    def test_r7_jump_table_wrong_target_is_mismatch(self):
        r = self._jtbl_case((ADDR + 0x10, ADDR + 0x18))
        self.assertEqual(r.category, M.MISMATCH)

    def test_r7_constant_content_mismatch(self):
        r = self._jtbl_case((ADDR + 0x10, ADDR + 0x14), const=b"\x00\x00\x00\x40")
        self.assertEqual(r.category, M.MISMATCH)

    def test_r7_without_memory_stays_unverified(self):
        orig = words(0x3C010050, 0x8C210000, JR_RA, NOP)
        comp = CompiledFunction("f", words(0x3C010000, 0x8C210000, JR_RA, NOP),
                                [Reloc(0, M.R_MIPS_HI16, "@1"), Reloc(4, M.R_MIPS_LO16, "@1")])
        r = M.compare(orig, comp, ADDR)
        self.assertEqual(r.category, M.NORMALIZED)
        self.assertFalse(r.is_match)

    def test_literal_gp_constant_verified_by_content(self):
        # lwc1 $f0, -0x7FF0($gp) -> literal 0.2f at GP-0x7FF0
        orig = words(0xC7808010, JR_RA, NOP)
        comp = CompiledFunction("f", words(0xC7800000, JR_RA, NOP), [Reloc(0, M.R_MIPS_LITERAL, "@2")], 0, "<.text>",
                                {"@2": M.LocalSection(".lit4:@2", struct.pack("<f", 0.2), [])})
        base = M.GP_VALUE - 0x7FF0
        good = struct.pack("<f", 0.2)
        r = M.compare(orig, comp, ADDR, {}, read_mem=lambda a, n: good[a - base:a - base + n])
        self.assertTrue(r.is_match, r.reasons)
        bad = struct.pack("<f", 0.25)
        r = M.compare(orig, comp, ADDR, {}, read_mem=lambda a, n: bad[a - base:a - base + n])
        self.assertEqual(r.category, M.MISMATCH)

    def test_mismatch_outranks_unsupported(self):
        orig = words(0x3C020085, 0x24020001, JR_RA, NOP)
        comp = cf(words(0x3C020000, 0x24020002, JR_RA, NOP), (0, 37, "x"))
        self.assertEqual(M.compare(orig, comp, ADDR).category, M.MISMATCH)


def _env_ready() -> bool:
    return (REPO / "orig" / "SLUS_218.46").exists() and (REPO / "tools" / "local" / "wibo").exists() and \
        (REPO / "tools" / "local" / "mwcps2" / "mwcps2-3.0.3-020716" / "mwccps2.exe").exists()


def run_match(*args: str) -> tuple[int, str]:
    p = subprocess.run([sys.executable, str(REPO / "tools" / "scripts" / "match_function.py"), *args],
                       capture_output=True, text=True, timeout=600)
    return p.returncode, p.stdout + p.stderr


@unittest.skipUnless(_env_ready(), "needs orig/SLUS_218.46, tools/local/wibo and mwcps2-3.0.3-020716")
class RegressionTests(unittest.TestCase):
    def test_006FF170_exact(self):
        rc, out = run_match("src/unsorted/func_006FF170.c", "0x006FF170", "32", "--flags=-O4,p")
        self.assertEqual(rc, 0, out)
        self.assertIn("EXACT", out)

    def test_006FF170_O2_negative_control(self):
        rc, out = run_match("src/unsorted/func_006FF170.c", "0x006FF170", "32", "--flags=-O2,p")
        self.assertEqual(rc, 1, out)
        self.assertIn("MISMATCH", out)
        self.assertIn("size differs: compiled 36 bytes, original 32 bytes", out)

    def test_002392E0_normalized_verified(self):
        rc, out = run_match("src/unsorted/CPathDatabaseWrapper_Construct_002392E0.c", "0x002392E0", "24")
        self.assertEqual(rc, 0, out)
        self.assertIn("NORMALIZED (symbols verified)", out)

    def test_002C3EF0_speed_mode_negative_control(self):
        # Evidence that the game is not built with ,p: the constant division by 30 becomes a magic multiply.
        rc, out = run_match("src/unsorted/func_002C3EF0.cpp", "0x002C3EF0", "168", "--flags=-O4,p")
        self.assertEqual(rc, 1, out)
        self.assertIn("MISMATCH", out)

    def test_002392E0_wrong_symbol_negative_control(self):
        rc, out = run_match("tests/fixtures/func_002392E0_wrong_symbol.c", "0x002392E0", "24")
        self.assertEqual(rc, 1, out)
        self.assertIn("wrong symbol address", out)

    def test_all_recorded_matches_still_match(self):
        import json
        for ev in sorted((REPO / "analysis" / "matches").glob("0x*.json")):
            e = json.loads(ev.read_text())
            if not e["counts_as_match"]:
                continue
            i = e["inputs"]
            with self.subTest(function=e["function"]):
                rc, out = run_match(i["source"], e["function"], str(e["size"]), "--compiler", i["compiler"],
                                    f"--flags={i['flags']}", "--symbol", e["symbol"],
                                    "--module", e.get("module", "SLUS_218.46"))
                self.assertEqual(rc, 0, out)
                self.assertIn(e["category"], out)


@unittest.skipUnless(_env_ready(), "needs orig/, wibo and mwcps2 builds")
class FamilyRegressionTests(unittest.TestCase):
    """Recompile each committed generated family source and re-verify every recorded member."""

    def test_recorded_families(self):
        import json
        import tempfile
        import match_function as mf
        for ev in sorted((REPO / "analysis" / "matches").glob("family_*.json")):
            e = json.loads(ev.read_text())
            src = REPO / e["generated_source"]
            self.assertEqual(M.sha256(src.read_bytes()), e["generated_source_sha256"], f"{src} changed")
            with tempfile.TemporaryDirectory() as td:
                obj = Path(td) / "f.o"
                if not e.get("separate_tu"):
                    ok, log = mf.compile_to_object(src, e["compiler"], e["flags"], obj)
                    self.assertTrue(ok, log)
                symmap = M.load_symbol_map(REPO / "config" / "symbols.txt")
                for it in e["results"]:
                    if not it["counts_as_match"]:
                        continue
                    if e.get("separate_tu"):
                        ok, log = mf.compile_to_object(src, e["compiler"],
                                                       f"{e['flags']} -DFAMILY_INSTANCE={it['instance']}", obj)
                        self.assertTrue(ok, log)
                    addr = int(it["function"], 16)
                    orig = M.original_bytes(REPO / "orig" / it["module"], addr, it["size"])
                    self.assertEqual(M.sha256(orig), it["original_bytes_sha256"])
                    image = REPO / "orig" / it["module"]
                    r = M.compare(orig, M.read_object(obj, it["symbol"]), addr, symmap,
                                  read_mem=lambda a, n, image=image: M.read_image(image, a, n))
                    self.assertTrue(r.is_match, f"{ev.name} {it['module']}@{it['function']}: {r.category} {r.reasons}")


if __name__ == "__main__":
    unittest.main()
