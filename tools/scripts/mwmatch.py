"""Relocation-aware function comparison for Metrowerks PS2 objects against SLUS_218.46.

Library used by match_function.py and tests/test_mwmatch.py. Pure Python + stdlib; rabbitizer is used for
diagnostic disassembly only when installed.

RESULT CATEGORIES (exactly one per comparison)
  EXACT        compiled function bytes == original bytes. Independent of any normalisation.
  NORMALIZED   bytes differ, and every differing word is fully explained by a supported relocation:
               bits outside the relocated field are identical, and the field resolves to a consistent
               original target for its symbol (rules R1-R6 below).
  MISMATCH     a differing word has no relocation, differs outside a relocated field, sizes differ,
               a symbol resolves to two different original targets, or a symbol resolves to an address
               that contradicts the expected address (symbol map / address-based name).
  UNSUPPORTED  the function carries a relocation type this tool does not model (it is listed).
  INSUFFICIENT a relocation cannot be resolved from the available evidence (e.g. HI16 without a LO16 of
               the same symbol inside the function), and no other rule already gave MISMATCH.

A NORMALIZED result also reports `symbols_verified`: True only if every relocated symbol's resolved
address equals an independently known address (config/symbols.txt or the address-based naming
convention func_XXXXXXXX / D_XXXXXXXX / sym_XXXXXXXX). Project rule: inventory status MATCHED requires
EXACT, or NORMALIZED with symbols_verified=True.

NORMALISATION RULES (MIPS REL, as emitted by mwccps2 3.0.x; observed in experiment X4)
  R1 R_MIPS_26   (type 4):  field = low 26 bits. Original target T = ((P+4) & 0xF0000000) | field<<2.
                            Object addend A = obj_field<<2. Resolved S = T - A.
  R2 R_MIPS_HI16 (type 5) + R_MIPS_LO16 (type 6): fields = low 16 bits. Each LO16 is paired with the
                            nearest preceding (in reloc order) HI16 of the same symbol; pairs may interleave
                            with other symbols. Original address = (hi<<16) + sext(lo); object AHL likewise;
                            S = orig - AHL. A HI16 with no LO16 of its symbol => INSUFFICIENT.
  R3 R_MIPS_GPREL16 (type 7): field = low 16 bits. S = GP + sext(orig_field) - sext(obj_field).
                            GP = 0x00877F70 (.reginfo of SLUS_218.46).
  R3b R_MIPS_LITERAL (type 8): $gp-relative reference to a compiler-local literal (.lit4/.lit8), resolved as R3;
                            the literal itself is then verified by content under R7.
  R4 R_MIPS_32   (type 2):  whole word. S = orig_word - obj_word.
  R5 Consistency: all references to one symbol (section symbols keyed by section name) must give one S.
  R7 Compiler-local data (jump tables, constants) referenced through a section symbol (e.g. "<.rodata>"):
     verified by content -- the compiled section must equal original memory at the resolved address, and
     every R_MIPS_32 entry into the function's own section must hold the corresponding original code
     address (verify_local_section). A failed R7 check is a MISMATCH.
  R6 Expectation: if the symbol's address is known (symbol map or name convention), S must equal it.
     Name conventions: func_/D_/sym_/jtbl_/lbl_XXXXXXXX, and MW vtables __vt__10C_XXXXXXXX of placeholder
     classes named C_<vtable address>, and MW destructors __dt__11CD_XXXXXXXXFv of placeholder classes
     named CD_<destructor address>.
  Words not covered by a relocation must be identical. Nothing else is ever masked.
"""
from __future__ import annotations

import hashlib
import re
import struct
from dataclasses import dataclass, field
from pathlib import Path

GP_VALUE = 0x00877F70
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL = 2, 4, 5, 6, 7, 8
RELOC_NAMES = {R_MIPS_32: "R_MIPS_32", R_MIPS_26: "R_MIPS_26", R_MIPS_HI16: "R_MIPS_HI16",
               R_MIPS_LO16: "R_MIPS_LO16", R_MIPS_GPREL16: "R_MIPS_GPREL16", R_MIPS_LITERAL: "R_MIPS_LITERAL"}
FIELD_MASK = {R_MIPS_32: 0xFFFFFFFF, R_MIPS_26: 0x03FFFFFF, R_MIPS_HI16: 0xFFFF, R_MIPS_LO16: 0xFFFF,
              R_MIPS_GPREL16: 0xFFFF, R_MIPS_LITERAL: 0xFFFF}
NAME_ADDR_RE = re.compile(r"^(?:func|D|sym|jtbl|lbl)_([0-9A-Fa-f]{8})$")
# Member functions named after their address: MW mangles `func_XXXXXXXX` inside a class as
# func_XXXXXXXX__<len><class>F<params>; the address is the name's.
MEMBER_ADDR_RE = re.compile(r"^func_([0-9A-Fa-f]{8})__\d+\w*F.*$")
# Placeholder C++ classes are named after their vtable address: class C_XXXXXXXX -> MW vtable symbol
# __vt__10C_XXXXXXXX, which therefore verifies against address XXXXXXXX.
VTABLE_ADDR_RE = re.compile(r"^__vt__10C_([0-9A-Fa-f]{8})$")
# A placeholder class known only by its out-of-line destructor is named CD_<destructor address>; its MW
# destructor symbol __dt__11CD_XXXXXXXXFv verifies against XXXXXXXX.
DTOR_ADDR_RE = re.compile(r"^__dt__11CD_([0-9A-Fa-f]{8})Fv$")
# A placeholder class known only by its out-of-line default constructor is named CC_<constructor address>.
CTOR_ADDR_RE = re.compile(r"^__ct__11CC_([0-9A-Fa-f]{8})F.*$")
# A placeholder class known by both its constructor and destructor is named CO_<ctor address>_<dtor address>
# (e.g. global objects built and registered for destruction by a static initialiser). Constructor arguments
# only change the mangled parameter suffix.
CO_CTOR_RE = re.compile(r"^__ct__20CO_([0-9A-Fa-f]{8})_[0-9A-Fa-f]{8}F.*$")
CO_DTOR_RE = re.compile(r"^__dt__20CO_[0-9A-Fa-f]{8}_([0-9A-Fa-f]{8})Fv$")

EXACT, NORMALIZED, MISMATCH, UNSUPPORTED, INSUFFICIENT = "EXACT", "NORMALIZED", "MISMATCH", "UNSUPPORTED", \
    "INSUFFICIENT"


def sext16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


# --------------------------------------------------------------------------------------------- ELF input
@dataclass
class Reloc:
    offset: int          # byte offset relative to the start of the function
    rtype: int
    symbol: str          # symbol name; section symbols are "<section name>"

    @property
    def type_name(self) -> str:
        return RELOC_NAMES.get(self.rtype, f"type{self.rtype}")


@dataclass
class LocalSection:
    """A data section of the compiled object referenced through its section symbol (e.g. jump tables,
    float constants): raw bytes plus its R_MIPS_32 relocations (offset, target symbol, in-place addend)."""
    name: str
    data: bytes
    relocs: list[tuple[int, str, int]]


@dataclass
class CompiledFunction:
    name: str
    code: bytes
    relocs: list[Reloc]
    func_offset: int = 0                                     # st_value of the function in its section
    text_symbol: str = ""                                    # "<.text...>" name of the function's section
    local_sections: dict = field(default_factory=dict)       # "<.rodata>" -> LocalSection


def _sections(d: bytes):
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]

    def nm(off: int, base: int) -> str:
        return d[base + off: d.index(b"\0", base + off)].decode("latin1")
    names = [nm(s[0], stro) for s in secs]
    return secs, names, nm


def read_object(path: Path, func_name: str | None = None) -> CompiledFunction:
    """Extract one FUNC symbol's bytes and the relocations that fall inside it."""
    d = path.read_bytes()
    secs, names, nm = _sections(d)
    symtab_i = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab_i]
    strtab = secs[st[6]][4]
    syms = []
    for i in range(st[5] // 16):
        st_name, st_value, st_size, st_info, _other, st_shndx = struct.unpack_from("<IIIBBH", d, st[4] + i * 16)
        name = nm(st_name, strtab) if st_name else ""
        if (st_info & 0xF) == 3 and st_shndx < len(names):      # STT_SECTION
            name = "<" + names[st_shndx] + ">"
        syms.append((name, st_value, st_size, st_info & 0xF, st_shndx))
    funcs = [s for s in syms if s[3] == 2 and s[2] > 0]
    if func_name:
        funcs = [s for s in funcs if s[0] == func_name]
    if len(funcs) != 1:
        raise ValueError(f"expected exactly one FUNC symbol{' named ' + func_name if func_name else ''} in {path}, "
                         f"found {[s[0] for s in funcs]}")
    fname, fval, fsize, _t, fsec = funcs[0]
    sec = secs[fsec]
    code = d[sec[4] + fval: sec[4] + fval + fsize]
    relocs = []
    for i, s in enumerate(secs):
        if s[1] == 9 and s[7] == fsec:                          # SHT_REL applying to the function's section
            for j in range(s[5] // 8):
                r_off, r_info = struct.unpack_from("<II", d, s[4] + j * 8)
                if fval <= r_off < fval + fsize:
                    relocs.append(Reloc(r_off - fval, r_info & 0xFF, syms[r_info >> 8][0]))
        if s[1] == 4 and s[7] == fsec:                          # SHT_RELA: not emitted by mwccps2 3.0.x
            raise ValueError("RELA relocations are not supported")
    local = {}
    datasecs = {i for i, s in enumerate(secs) if s[1] == 1 and i != fsec and names[i].lstrip(".").split(".")[0]
                in ("rodata", "data", "sdata", "rdata", "sdata2", "lit4", "lit8")}
    bsssecs = {i for i, s in enumerate(secs) if s[1] == 8 and names[i].lstrip(".").split(".")[0] in ("bss", "sbss")}
    secrel: dict[int, list[tuple[int, str, int]]] = {i: [] for i in datasecs}
    for rs in secs:
        if rs[1] == 9 and rs[7] in datasecs:
            base = secs[rs[7]][4]
            for k in range(rs[5] // 8):
                r_off, r_info = struct.unpack_from("<II", d, rs[4] + k * 8)
                add = struct.unpack_from("<I", d, base + r_off)[0] if (r_info & 0xFF) == R_MIPS_32 else -1
                secrel[rs[7]].append((r_off, syms[r_info >> 8][0], add))
    for i in datasecs:                                       # whole sections via their section symbol
        s = secs[i]
        local["<" + names[i] + ">"] = LocalSection(names[i], d[s[4]: s[4] + s[5]], secrel[i])
    for name, val, size, typ, shndx in syms:                 # compiler-local objects such as @14 (jump tables)
        if shndx in datasecs and name and not name.startswith("<") and size > 0 and typ in (0, 1):
            s = secs[shndx]
            rl = [(o - val, sy, a) for o, sy, a in secrel[shndx] if val <= o < val + size]
            local[name] = LocalSection(f"{names[shndx]}:{name}", d[s[4] + val: s[4] + val + size], rl)
        elif shndx in bsssecs and name.startswith("@") and size > 0 and typ in (0, 1):
            # compiler-local zero-initialised objects (e.g. the destructor-chain node of a global object):
            # content is all zero; verified against the original's zero-filled (memsz > filesz) region.
            local[name] = LocalSection(f"{names[shndx]}:{name}", bytes(size), [])
    return CompiledFunction(fname, code, relocs, fval, "<" + names[fsec] + ">", local)


def original_bytes(elf_path: Path, addr: int, size: int) -> bytes:
    """Bytes at runtime address ADDR from the main ELF or from an MWo3 overlay file (header mapped at load)."""
    d = elf_path.read_bytes()
    if d[:4] == b"MWo3":
        load, text, data = struct.unpack_from("<III", d, 8)
        if load <= addr and addr + size <= load + 0x40 + text + data:
            return d[addr - load: addr - load + size]
        raise ValueError(f"0x{addr:08X}+{size} is outside overlay {elf_path.name}")
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    for i in range(phnum):
        _t, off, vaddr, _p, filesz, _m, _f, _a = struct.unpack_from("<8I", d, phoff + i * phentsize)
        if vaddr <= addr and addr + size <= vaddr + filesz:
            return d[off + addr - vaddr: off + addr - vaddr + size]
        if vaddr + filesz <= addr and addr + size <= vaddr + _m:     # zero-filled part of the segment (.bss)
            return bytes(size)
    raise ValueError(f"0x{addr:08X}+{size} is not inside a file-backed segment of {elf_path.name}")


def read_image(image: Path, addr: int, size: int) -> bytes:
    """Original bytes at ADDR from the given module; overlay modules fall back to the main ELF for addresses
    outside the overlay (overlays reference main-ELF data)."""
    try:
        return original_bytes(image, addr, size)
    except ValueError:
        main = image.parent.parent.parent / "SLUS_218.46" if image.name != "SLUS_218.46" else image
        return original_bytes(main, addr, size)


# names that tools/naming gave to former func_<ADDR> functions: their member-function form NAME__<len><class>F...
# (pointer-to-member tables) verifies against NAME's address, as func_<ADDR>__... does under MEMBER_ADDR_RE.
RENAMED_FUNCS: set[str] = set()
RENAMED_MEMBER_RE = re.compile(r"^([A-Za-z_]\w*?)__\d+\w*F.*$")


def load_symbol_map(path: Path) -> dict[str, int]:
    """config/symbols.txt: `name = 0xADDR;` per line, `//` comments (splat-compatible subset)."""
    out: dict[str, int] = {}
    if not path.exists():
        return out
    for raw in path.read_text().splitlines():
        line = raw.split("//", 1)[0].strip()
        m = re.match(r"^([A-Za-z_][\w$.]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;?", line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
            if "tools/naming" in raw:
                RENAMED_FUNCS.add(m.group(1))
    return out


def expected_address(symbol: str, symmap: dict[str, int]) -> int | None:
    if symbol in symmap:
        return symmap[symbol]
    m = (NAME_ADDR_RE.match(symbol) or MEMBER_ADDR_RE.match(symbol) or VTABLE_ADDR_RE.match(symbol) or DTOR_ADDR_RE.match(symbol)
         or CTOR_ADDR_RE.match(symbol) or CO_CTOR_RE.match(symbol) or CO_DTOR_RE.match(symbol))
    if m:
        return int(m.group(1), 16)
    m = RENAMED_MEMBER_RE.match(symbol)
    if m and m.group(1) in RENAMED_FUNCS and m.group(1) in symmap:
        return symmap[m.group(1)]
    return None


# --------------------------------------------------------------------------------------------- compare
@dataclass
class WordDiff:
    offset: int
    original: int
    compiled: int
    reloc: str | None
    verdict: str


@dataclass
class Resolution:
    symbol: str
    rtype: str
    offset: int
    resolved: int | None
    note: str = ""


@dataclass
class CompareResult:
    category: str
    reasons: list[str] = field(default_factory=list)
    word_diffs: list[WordDiff] = field(default_factory=list)
    resolutions: list[Resolution] = field(default_factory=list)
    symbols: dict[str, int] = field(default_factory=dict)
    symbols_verified: bool = False
    unverified_symbols: list[str] = field(default_factory=list)
    words_equal: int = 0
    words_total: int = 0

    @property
    def is_match(self) -> bool:
        return self.category == EXACT or (self.category == NORMALIZED and self.symbols_verified)


def verify_local_section(sec: "LocalSection", base: int, comp: CompiledFunction, func_addr: int,
                         read_mem, symmap: dict[str, int] | None = None) -> tuple[bool, str]:
    """Rule R7: a compiler-local data section referenced through its section symbol is verified by content.
    Its bytes must equal original memory at the resolved base; each R_MIPS_32 entry pointing into the function's
    own section must equal func_addr + (addend - function offset) (jump-table targets). Any other relocation
    inside the section makes it unverifiable here."""
    try:
        mem = read_mem(base, len(sec.data))
    except Exception as e:                                    # outside the image
        return False, f"cannot read original memory at 0x{base:08X}: {e}"
    reloc_at = {off: (sym, add) for off, sym, add in sec.relocs}
    for off in range(0, len(sec.data) - len(sec.data) % 4, 4):
        o = struct.unpack_from("<I", mem, off)[0]
        if off in reloc_at:
            sym, add = reloc_at[off]
            if add >= 0 and sym == comp.text_symbol:
                want = (func_addr + add - comp.func_offset) & 0xFFFFFFFF
            elif add >= 0 and sym == comp.name:
                want = (func_addr + add) & 0xFFFFFFFF
            elif add >= 0 and (exp := expected_address(sym, symmap or {})) is not None:
                want = (exp + add) & 0xFFFFFFFF        # e.g. pointer-to-member constants naming func_XXXXXXXX
            else:
                return False, f"{sec.name}+0x{off:x}: relocation to {sym} not verifiable"
            if o != want:
                return False, f"{sec.name}+0x{off:x}: original 0x{o:08X}, expected code address 0x{want:08X}"
        elif mem[off:off + 4] != sec.data[off:off + 4]:
            return False, f"{sec.name}+0x{off:x}: content differs (original {mem[off:off+4].hex()}, " \
                          f"compiled {sec.data[off:off+4].hex()})"
    if mem[len(sec.data) - len(sec.data) % 4:] != sec.data[len(sec.data) - len(sec.data) % 4:]:
        return False, f"{sec.name}: trailing bytes differ"
    return True, f"{sec.name} ({len(sec.data)} bytes) content verified at 0x{base:08X}"


def compare(orig: bytes, comp: CompiledFunction, func_addr: int, symmap: dict[str, int] | None = None,
            gp: int = GP_VALUE, read_mem=None) -> CompareResult:
    symmap = symmap or {}
    code = comp.code
    n = len(orig) // 4
    res = CompareResult(category=EXACT, words_total=n)
    if len(code) != len(orig):
        res.category = MISMATCH
        res.reasons.append(f"size differs: compiled {len(code)} bytes, original {len(orig)} bytes")
    ow = list(struct.unpack(f"<{len(orig) // 4}I", orig[: len(orig) // 4 * 4]))
    cw = list(struct.unpack(f"<{len(code) // 4}I", code[: len(code) // 4 * 4]))
    res.words_equal = sum(1 for a, b in zip(ow, cw) if a == b)
    if code == orig:
        # Still resolve relocations (evidence + R5/R6 checks) but the category stays EXACT unless R6 fails.
        pass

    by_off: dict[int, Reloc] = {}
    unsupported = []
    for r in comp.relocs:
        if r.rtype not in FIELD_MASK:
            unsupported.append(r)
        if r.offset % 4 or r.offset in by_off:
            res.reasons.append(f"unexpected relocation layout at +0x{r.offset:x} ({r.type_name})")
        by_off[r.offset] = r

    # 1. Per-word comparison: only relocated fields may differ.
    hard_mismatch = res.category == MISMATCH
    for i in range(min(len(ow), len(cw))):
        o, c = ow[i], cw[i]
        r = by_off.get(i * 4)
        if o == c:
            continue
        if r is None:
            res.word_diffs.append(WordDiff(i * 4, o, c, None, "differs, no relocation"))
            hard_mismatch = True
        elif r.rtype not in FIELD_MASK:
            res.word_diffs.append(WordDiff(i * 4, o, c, r.type_name, "unsupported relocation"))
        elif (o & ~FIELD_MASK[r.rtype]) != (c & ~FIELD_MASK[r.rtype]) & 0xFFFFFFFF:
            res.word_diffs.append(WordDiff(i * 4, o, c, r.type_name, "differs outside relocated field"))
            hard_mismatch = True
        else:
            res.word_diffs.append(WordDiff(i * 4, o, c, r.type_name, "relocated field only"))

    # 2. Resolve every supported relocation against the original bytes (R1-R4).
    insufficient = []
    if len(ow) == len(cw):
        his: dict[str, list[Reloc]] = {}
        for r in comp.relocs:                                  # reloc order, as R_MIPS ABI pairs them
            i = r.offset // 4
            o, c = ow[i], cw[i]
            p = func_addr + r.offset
            if r.rtype == R_MIPS_26:
                t = ((p + 4) & 0xF0000000) | ((o & 0x03FFFFFF) << 2)
                s = t - ((c & 0x03FFFFFF) << 2)
                res.resolutions.append(Resolution(r.symbol, r.type_name, r.offset, s & 0xFFFFFFFF))
            elif r.rtype == R_MIPS_HI16:
                his.setdefault(r.symbol, []).append(r)
            elif r.rtype == R_MIPS_LO16:
                cand = [h for h in his.get(r.symbol, [])]
                if not cand:
                    res.resolutions.append(Resolution(r.symbol, r.type_name, r.offset, None, "LO16 without HI16"))
                    insufficient.append(f"LO16 at +0x{r.offset:x} ({r.symbol}) has no preceding HI16")
                    continue
                h = cand[-1]
                hi_o, hi_c = ow[h.offset // 4] & 0xFFFF, cw[h.offset // 4] & 0xFFFF
                orig_addr = ((hi_o << 16) + sext16(o)) & 0xFFFFFFFF
                ahl = ((hi_c << 16) + sext16(c)) & 0xFFFFFFFF
                s = (orig_addr - ahl) & 0xFFFFFFFF
                res.resolutions.append(Resolution(r.symbol, "HI16/LO16", r.offset, s,
                                                  f"HI16 at +0x{h.offset:x}"))
                h.__dict__["paired"] = True
            elif r.rtype in (R_MIPS_GPREL16, R_MIPS_LITERAL):
                s = (gp + sext16(o) - sext16(c)) & 0xFFFFFFFF
                res.resolutions.append(Resolution(r.symbol, r.type_name, r.offset, s))
            elif r.rtype == R_MIPS_32:
                res.resolutions.append(Resolution(r.symbol, r.type_name, r.offset, (o - c) & 0xFFFFFFFF))
        for sym, hs in his.items():
            for h in hs:
                if not h.__dict__.get("paired"):
                    insufficient.append(f"HI16 at +0x{h.offset:x} ({sym}) has no LO16 in this function")

    # 3. Consistency (R5) and expectation (R6).
    conflict = []
    for rz in res.resolutions:
        if rz.resolved is None:
            continue
        prev = res.symbols.get(rz.symbol)
        if prev is not None and prev != rz.resolved:
            conflict.append(f"{rz.symbol}: resolves to 0x{prev:08X} and 0x{rz.resolved:08X}")
        res.symbols.setdefault(rz.symbol, rz.resolved)
    wrong = []
    unverified = []
    for sym, addr in res.symbols.items():
        exp = expected_address(sym, symmap)
        if exp is None and sym in comp.local_sections and read_mem is not None:
            ok, why = verify_local_section(comp.local_sections[sym], addr, comp, func_addr, read_mem, symmap)
            res.reasons.append(("R7 " if ok else "R7 failed: ") + why)
            if ok:
                continue
            wrong.append(f"{sym}: {why}")
            continue
        if exp is None:
            unverified.append(sym)
        elif exp != addr:
            wrong.append(f"{sym}: expected 0x{exp:08X}, original code uses 0x{addr:08X}")
    res.unverified_symbols = sorted(unverified)
    res.symbols_verified = not unverified and not insufficient

    # 4. Category.
    if conflict:
        res.reasons += ["inconsistent symbol: " + x for x in conflict]
    if wrong:
        res.reasons += ["wrong symbol address: " + x for x in wrong]
    if hard_mismatch or conflict or wrong:
        res.category = MISMATCH
        for wd in res.word_diffs:
            if wd.verdict in ("differs, no relocation", "differs outside relocated field"):
                res.reasons.append(f"+0x{wd.offset:x}: {wd.verdict}")
    elif unsupported:
        res.category = UNSUPPORTED
        res.reasons += [f"unsupported relocation {r.type_name} at +0x{r.offset:x} ({r.symbol})" for r in unsupported]
    elif insufficient:
        res.category = INSUFFICIENT
        res.reasons += insufficient
    elif code == orig:
        res.category = EXACT
    else:
        res.category = NORMALIZED
        if unverified:
            res.reasons.append("symbol addresses inferred, not independently verified: " + ", ".join(unverified))
    return res


# --------------------------------------------------------------------------------------------- report
def disasm(word: int, vram: int) -> str:
    try:
        import rabbitizer
        return rabbitizer.Instruction(word, vram=vram, category=rabbitizer.InstrCategory.R5900).disassemble()
    except Exception:                                          # rabbitizer optional
        return ""


def format_report(res: CompareResult, func_addr: int, verbose: bool = False) -> str:
    lines = [f"{res.category}{' (symbols verified)' if res.category == NORMALIZED and res.symbols_verified else ''}"
             f"  words equal {res.words_equal}/{res.words_total}"]
    for r in res.reasons:
        lines.append(f"  reason: {r}")
    for sym, addr in sorted(res.symbols.items()):
        lines.append(f"  symbol {sym} -> 0x{addr:08X}")
    shown = res.word_diffs if verbose else [w for w in res.word_diffs if w.verdict != "relocated field only"]
    for wd in shown[:40]:
        a = func_addr + wd.offset
        lines.append(f"  +0x{wd.offset:03x} {a:08X}  orig {wd.original:08x} {disasm(wd.original, a):34}"
                     f" comp {wd.compiled:08x} {disasm(wd.compiled, a):34} [{wd.reloc or '-'}] {wd.verdict}")
    return "\n".join(lines)


def side_by_side(orig: bytes, code: bytes, func_addr: int) -> str:
    """Full listings, original left and compiled right; '*' marks differing words."""
    n = max(len(orig), len(code)) // 4
    out = []
    for i in range(n):
        o = struct.unpack_from("<I", orig, i * 4)[0] if i * 4 < len(orig) else None
        c = struct.unpack_from("<I", code, i * 4)[0] if i * 4 < len(code) else None
        a = func_addr + i * 4
        ls = f"{o:08x} {disasm(o, a)}" if o is not None else ""
        rs = f"{c:08x} {disasm(c, a)}" if c is not None else ""
        out.append(f"{'*' if o != c else ' '} +0x{i * 4:03x}  {ls:46} {rs}")
    return "\n".join(out)
