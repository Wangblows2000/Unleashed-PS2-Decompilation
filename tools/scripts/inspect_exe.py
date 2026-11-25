#!/usr/bin/env python3
"""Build the executable manifest for Sonic Unleashed (PS2).

Reads the user-supplied game files under orig/ (never modified) and writes
config/executables.json: size, SHA-256, format, load address, entry point,
segments and overlay headers for every executable module.

Usage:
    python3 tools/scripts/inspect_exe.py [--orig orig] [--out config/executables.json]

Formats handled:
  * EE main executable: ELF32 LE MIPS (e_flags 0x20924000 = R5900, EABI64, MIPS III).
  * Overlays (PS2ROOT/BIN/*.BIN): Metrowerks "MWo3" overlay record.
      0x00 magic "MWo3"
      0x04 overlay id (u32)       -- matches the ELF program-header order
      0x08 load address (u32)     -- the 0x40-byte header itself is loaded here
      0x0C text size  (u32)
      0x10 data size  (u32)
      0x14 bss size   (u32)
      0x18 word6 (u32)  TENTATIVE: static-initialiser table start
      0x1C word7 (u32)  TENTATIVE: static-initialiser table end
      0x20 name[32]
    file size == 0x40 + text + data; ELF segment memsz == file size + bss.
  * IOP modules (*.IRX): ELF type 0xFF80, R3000. Recorded, not analysed.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
from pathlib import Path

PT_LOAD = 1


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def parse_elf(d: bytes) -> dict:
    if d[:4] != b"\x7fELF":
        raise ValueError("not an ELF")
    (e_type, e_machine, _ver, e_entry, e_phoff, e_shoff, e_flags, _ehsize,
     e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", d, 16)
    segs = []
    for i in range(e_phnum):
        p_type, p_off, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from(
            "<8I", d, e_phoff + i * e_phentsize)
        segs.append(dict(index=i, type=p_type, offset=hex(p_off), vaddr=hex(p_vaddr), filesz=hex(p_filesz),
                         memsz=hex(p_memsz), flags=p_flags, align=hex(p_align)))
    secs = []
    names_off = None
    if e_shnum:
        shstr = struct.unpack_from("<10I", d, e_shoff + e_shstrndx * e_shentsize)
        names_off = shstr[4]
    for i in range(e_shnum):
        (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign,
         sh_entsize) = struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)
        name = ""
        if names_off is not None:
            end = d.find(b"\0", names_off + sh_name)
            name = d[names_off + sh_name:end].decode("latin1")
        secs.append(dict(index=i, name=name, type=sh_type, flags=sh_flags, addr=hex(sh_addr),
                         offset=hex(sh_offset), size=hex(sh_size)))
    out = dict(e_type=hex(e_type), e_machine=e_machine, e_flags=hex(e_flags), entry=hex(e_entry),
               segments=segs, sections=secs)
    for s in secs:
        if s["name"] == ".comment":
            o, n = int(s["offset"], 16), int(s["size"], 16)
            out["comment"] = [x.decode("latin1") for x in d[o:o + n].split(b"\0") if x]
        if s["name"] == ".reginfo":
            o = int(s["offset"], 16)
            gprmask, _, c1, c2, c3, gp = struct.unpack_from("<6I", d, o)
            out["reginfo"] = dict(gprmask=hex(gprmask), cprmask=[hex(c1), hex(c2), hex(c3)], gp_value=hex(gp))
    return out


def parse_mwo3(d: bytes) -> dict:
    if d[:4] != b"MWo3":
        raise ValueError("not MWo3")
    oid, load, text, data, bss, w6, w7 = struct.unpack_from("<7I", d, 4)
    name = d[0x20:0x40].split(b"\0", 1)[0].decode("latin1")
    return dict(magic="MWo3", overlay_id=oid, load_addr=hex(load), text_size=hex(text), data_size=hex(data),
                bss_size=hex(bss), word6=hex(w6), word7=hex(w7), name=name,
                header_plus_text_plus_data_equals_file=(0x40 + text + data == len(d)),
                mem_size=hex(len(d) + bss))


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--orig", default="orig")
    ap.add_argument("--out", default="config/executables.json")
    a = ap.parse_args()
    root = Path(a.orig)
    main_elf = root / "SLUS_218.46"
    d = main_elf.read_bytes()
    elf = parse_elf(d)
    manifest = dict(
        game="Sonic Unleashed",
        platform="PlayStation 2",
        revision=dict(serial="SLUS-21846", region="NTSC-U (USA)", languages="En,Ja,Fr,De,Es,It",
                      system_cnf=(root / "SYSTEM.CNF").read_text(errors="replace").strip().splitlines()
                      if (root / "SYSTEM.CNF").exists() else None),
        main=dict(filename=main_elf.name, size=len(d), sha256=sha256(d), format="ELF32 LE MIPS (R5900/EABI64)",
                  **elf),
        overlays=[],
        iop_modules=[],
    )
    elf_overlay_segments = [s for s in elf["segments"] if s["type"] == PT_LOAD and int(s["filesz"], 16) == 0
                            and int(s["memsz"], 16) > 0]
    for p in sorted((root / "PS2ROOT" / "BIN").glob("*.BIN")):
        b = p.read_bytes()
        h = parse_mwo3(b)
        seg = elf_overlay_segments[h["overlay_id"] - 1] if 0 < h["overlay_id"] <= len(elf_overlay_segments) else None
        h["elf_segment"] = seg["index"] if seg else None
        h["elf_segment_matches"] = bool(seg and seg["vaddr"] == h["load_addr"] and seg["memsz"] == h["mem_size"])
        manifest["overlays"].append(dict(filename="PS2ROOT/BIN/" + p.name, size=len(b), sha256=sha256(b),
                                         format="Metrowerks MWo3 overlay", **h))
    manifest["overlays"].sort(key=lambda o: o["overlay_id"])
    for p in sorted((root / "PS2ROOT" / "MODULES").glob("*")):
        b = p.read_bytes()
        kind = "IOP ELF module" if b[:4] == b"\x7fELF" and struct.unpack_from("<H", b, 16)[0] == 0xFF80 else \
            ("IOPRP image" if p.suffix.upper() == ".IMG" else "unknown")
        manifest["iop_modules"].append(dict(filename="PS2ROOT/MODULES/" + p.name, size=len(b), sha256=sha256(b),
                                            format=kind))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"wrote {out}: main {manifest['main']['sha256'][:16]}..., {len(manifest['overlays'])} overlays, "
          f"{len(manifest['iop_modules'])} IOP files; all overlay segments match: "
          f"{all(o['elf_segment_matches'] for o in manifest['overlays'])}")


if __name__ == "__main__":
    main()
