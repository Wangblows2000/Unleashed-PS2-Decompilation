# Completeness audit (docs/PERF_RESCUE.md: untested is not unused)

Audit of 2026-12-20. Static only: no emulator run. Tool: `tests/mem/completeness.py BUILD_GAME_DIR SLUS_ELF PSDATA_BIN`.

Inputs: the newest local `build/game` (main checkout, report.txt of 2026-12-14 17:29: `missing 47 compile_fail 154`, the
same counts as the b190p gate file build-gate/b190p.txt), the original SLUS_218.46, build/psdata.bin. The three
headline findings below were re-checked against the b190p ELF (build-deck/b190p/unleashed.elf, `sh-elf-nm`): the
functions named there are absent from it too. Rerun the tool on a fresh `build/game` before acting on the long tail.

## 1. What the gate numbers mean

| gate number | what it really is | risk |
|---|---|---|
| trap stubs 47 | 0 trap stubs are emitted. All 47 `missing` rows are runtime symbols the platform link provides (`dc_hw_*`, `dc_vu0_*`, `ps2_*`, `mips_resolve*`, `memcpy`, libgcc `__ashldi3` ...). stubs.c contains no `trap("...")` body. | none |
| compile_fail 154 | 153 are decomp C/C++ units that did not compile and were then translated from the original binary (`[-> bin2asm fallback]`): complete code. 1 has no translation: `func_00682298`. | see 2 |
| GAME: MISSING 0 | consistent with 0 trap stubs: this line can no longer appear. | none |

tools/trapgate.py counts `missing` rows as trap stubs. The count is stable, so the gate still detects changes, but the
name is wrong: a real unresolved game symbol would show as a 48th row.

## 2. func_00682298 (the one unit without a translation): truly unreachable

- 0x682298 is not a function. It is a `switch` case label inside the linked `func_006821A8` (libc number parser).
- The eight data words equal to 0x00682298 (0x82DFC4..0x82DFE0) are that function's jump table.
- The linked translation handles it: build/game/mips2c/func_006821A8.cpp `case 0x00682298u: goto L00682298;`.
- Nothing calls it (0 `jal`), it has no game_funcs entry, and its jump-table words are (correctly) not patched.
- Do not "fix" the compile failure: if the fragment linked as a function, fnptr could rewrite the jump-table words to
  an SH-4 address and the switch would miss its case. Proper fix: drop jump-table labels from the function inventory.

## 3. The real completeness risk: functions reached only through data and not linked

A call through a data word whose target is not linked stops in `mips_resolve`
("GAME: computed call to PS2 code XXXXXXXX not linked", src/platform/dc_mips_rt.c). Neither gate number sees this class.

Of 29,741 discovered function addresses, 25,809 are linked entries and 3,970 are not (483 game code, 3,477 SDK/CRI range,
10 outside the main text, not analysed). Classification (class definitions in the tool's docstring):

| region | CALL | DATA | data? | frag | dead |
|---|---|---|---|---|---|
| game (< 0x650000) | 335 | 66 | 14 | 1 | 67 |
| SDK / CRI (>= 0x650000) | 225 | 0 | 130 | 12 | 3110 |

- CALL (called by `jal` from a linked function's address range, yet no link symbol): reachable-and-replaced. 216 are
  in build/game/inline.txt (tiny leaves / thunks that mips2c expands at the call site); the others are C++ inline
  members of decomp units and SDK functions replaced by natives (sdk_map.txt aliases, GAME_WRAPS). The linker proves
  it: an out-of-line call would be an undefined symbol, and there are none.
- dead / frag: no reference from linked code or data. Truly unreachable as far as static references go.
- data?: a data word equals the address but no linked pointer is nearby (integers, tables of unlinked library code).
  144 rows, not individually reviewed: low risk, listed in build-mem/completeness/unlinked.tsv.
- DATA: 66 rows, all in one table. See 3.1.

### 3.1 Reachable and trapping: the object class table 0x7BFE10 (HIGH)

`func_001F84C0` walks a table of 145 class records, stride 0x54, at 0x7BFE10. Each record holds three function pointers
at +0x48 / +0x4C / +0x50 (first at 0x7BFE58) and the class name at +0x58 (GIM_*, ENM_*, BOSS_*). gamelink's
`strided_run` links a column only while its words are consecutive main-code starts. Two things break that:

**(a) Three whole classes are not linked** (highest risk: the first use of the class crashes).
Records 101.. hold overlay code, which ends the walk of every column; the main-code classes after them were never
wanted. All three pointers of each are raw MIPS addresses in PSDATA and absent from the b190p ELF:

| record | class id | name in the table | functions not linked |
|---|---|---|---|
| 117 | 0x20000013 | ENM_KILLERBEE | func_0037C140, func_0037C1E0, func_0037C220 |
| 131 | 0x20000020 | ENM_EGG_TYPHOON_NIGHT | func_004A5540, func_004A5620, func_004A5660 |
| 135 | 0x20000024 | BOSS_EGGBEETLE | func_004D7790, func_004D77F0, func_004D7830 |

Callers: the table walker `func_001F84C0` and whatever creates an object by class id (the same path that creates every
gimmick and enemy). Any stage whose object placement uses one of these three ids reaches them. Which stages do was not
determined (needs the stage set data); Dragon Road, 0x12 and 0x3C evidently do not.

**(b) The optional third callback (+0x50) of 66 main-code classes is not linked.**
The slot is NULL in 22 records, a real function in 6 (GIM ring classes, linked through other references), and a
`return 0` leaf (`jr ra; daddu v0, zero, zero`; one is `lw a0, 0x2C(a0)`) in the rest. The column walk stops at the
first NULL, so those leaves were never wanted; their words are unpatched. The engine tests the slot for NULL and calls
it when set (that is why 22 records are NULL and the ring classes carry real code). The call site was not identified
(1,230 `lw r, 8(base); jalr r` sites in the text). Tested stages spawn many of these classes without a fault, so the
call happens on a path the tests do not take. Until the caller is known: reachable-and-trapping, medium risk.

Functions (75 = 9 + 66): build-mem/completeness/roots_class_table.txt.

### 3.2 One more data-only leaf (LOW)
`func_00283130` (`return 0`), data word 0x851F5C, two words after a pointer to linked `func_00282240`. Not covered by
the fix below; add it as a root if that record turns out to be a callback pair.

## 4. Prepared fixes (ws-xlate files: not applied, patch files only)

All under `<ws-mem worktree>/ports/dreamcast/build-mem/completeness/` (git-ignored):

1. `gamelink_strided_holes.patch` (tools/gamelink.py `strided_run`): after the dense walk, a column over the
   array's extent that holds only NULL, main-code starts or overlay code, with >= 3 starts, contributes all its
   starts. Applies to tex-b57 (`patch -p1 --dry-run` from ports/dreamcast: clean). Checked on the real data with
   `strided_test.py` (same function body): table 0x7BFE10 gains exactly the 75 functions above, all currently
   unlinked; the dense results stay a prefix. NOT checked: a gamelink run. Over random (address, stride) pairs the
   rule would add 91 unlinked functions in total, so real walked tables may pull in a few more than 75; read the new
   `objects` count and the code size after the first link.
   Expected cost: 66 leaves of 8-16 bytes and three class factories with their closures (size unknown until linked;
   the enemy code itself may be large: check the 16 MiB budget and the .cold order).
2. `roots_class_table.txt`: the same 75 functions as explicit roots (`GAME_ROOTS += $(shell cat ...)`), if the rule
   change is not wanted. The words then get patched by fnptr rule K2 (neighbouring code pointers).
3. Not written: removing jump-table labels from the inventory (section 2); a serial trace of record +0x50 calls.

## 5. Not covered by this audit
- Overlay images (stage overlays 0x8CEA00..0x9A6980): their own closures (tools/overlays.py) were not analysed. The
  class table shows 41 classes living in overlays; whether each overlay links all three of its record functions is the
  same question one level down.
- Function pointers built at run time in ways the discovery does not model.
- Whether the 144 `data?` rows are pointers.
