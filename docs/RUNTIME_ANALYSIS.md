# Runtime analysis (PCSX2)

Status: **not started** — evaluated on paper only in session 1. Nothing here is verified yet.

## Plan
- PCSX2 (user's Windows machine) debugger: breakpoints, memory/register views, call stack — use to confirm
  function boundaries, callers of overlay code, and global/struct layouts.
- Static vs runtime addresses: the main ELF loads at its link addresses (`0x000D0000…`), so no rebasing is
  expected; overlays load at their MWo3 header addresses (`0x008CEA00` enemy sets, `0x00983B00` bosses).
  Which overlay is resident at a time must come from runtime or from the loader code.
- EER ships `PCSX2SaveStateImporter.java` (in the extension's `ghidra_scripts/`): imports a PCSX2 save state
  into Ghidra. Modern PCSX2 compresses states with zstd by default; switch *Savestate Settings → Compression
  Method* to `Deflate64` (or older `SavestateZstdCompression=false`) first (per EER README).
- kh1's `sym2pcsx2.py` shows how to push names into PCSX2's debugger; adapt once names exist.

## When to use it
Only where it gives measurable value: overlay residency, indirect-call targets (C++ vtables, Squirrel
bindings), and verifying struct field meanings. Not a substitute for byte matching.
