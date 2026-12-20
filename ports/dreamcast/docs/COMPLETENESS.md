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
gimmick and enemy). Eight stages place them: section 6.

**(b) The optional third callback (+0x50) of 66 main-code classes is not linked.**
The slot is NULL in 22 records, a real function in 6 (GIM ring classes, linked through other references), and a
`return 0` leaf (`jr ra; daddu v0, zero, zero`; one is `lw a0, 0x2C(a0)`) in the rest. The column walk stops at the
first NULL, so those leaves were never wanted; their words are unpatched. Section 9 (added later) shows that no
code reads the slot: unreachable, kept linked by the fix only for uniformity.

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

## 5. Overlay closures and code pointers built at run time (part 2, 2026-12-20)

Tool: `tests/mem/completeness_ovl.py BUILD_DIR SLUS_ELF BIN_DIR` (checks O1-O5). Same local build as above
(build/overlays of 2026-12-14); static only. Result: the overlay side is complete; no new patch is needed.

| check | result | class |
|---|---|---|
| O5 overlay images (tools/overlays.py report) | 11 images, 8,522 functions; 0 unresolved words, 0 trap stubs, 0 compile failures, 0 unknown static initialisers, 0 invalid instructions | complete |
| O1 class table 0x7BFE10, the 41 overlay classes | every record's three pointers are function starts of exactly one overlay (ENM_DAY 16, ENM_NIGH 16, one per boss overlay x 9) and each word has that overlay's main-data patch, so dc_overlay attach rewrites it | reachable-and-linked |
| O3 overlay data words pointing into the main text | 0 pointers (101 words in that value range, none a known function start: numbers / strings). manifest: own_patches_main 0 for all 11 | nothing to link |
| O4 pointers built in overlay code (lui + addiu / ori) to main functions | 0 to an unlinked function | complete |
| O2 main-data words pointing into an overlay's text at a non-start | 92 words, 13 values: round numbers (0x900000, 0x900400, 0x910000, 0x960000, 0x8D0000) and mid-function offsets; 0x009A0568 alone is 72 of them (a 0x330-stride table 0x727D3C.., text only in MORAY, past the end of every other boss image). None is a function start in any overlay, so none is a call target; 855 more words are data / bss addresses of another overlay of the same region | not code pointers (low) |

One structural limit, same as the PS2: ENM_DAY and ENM_NIGH share 0x8CEA00 and the nine boss overlays share
0x983B00. A class-table word is only valid while its home overlay is resident. Creating a night enemy with ENM_DAY
resident runs whatever DAY code sits at that address on the PS2 too; this is stage data, not a port gap.

### 5.1 Main text: pointers built in code (O4), 3 hits
| target | built in | verdict |
|---|---|---|
| func_006D7B40, func_006D9600 (CRI Sofdec) | func_006D7B58, func_006D4F08 | reachable-and-replaced: both holders are native (`dc_mwPlyInitSfdFx`, `dc_mwPlyCreateSofdec`, sdk_map.txt); the original code that would pass the pointers never runs |
| func_0034DEF0 | func_0034DFA0 at 0x34DFC4 | see 5.2 |

### 5.2 Destructor pointers left as raw PS2 addresses in syms.ld (LOW)
Decomp family units name code addresses as data (`D_<address>`). gamelink maps 23 of them to the linked function
and leaves 5 as the raw PS2 number (the sixth raw one, D_00681890, is strcmp and resolves through game_funcs):

| symbol | passed to | linked code for it |
|---|---|---|
| D_000E2FD0, D_0034E050 | `func_00539F80(obj, dtor, node)` (MW global-object registration, static initialisers) | yes, under the GCC names `_ZN11CD_...D1Ev`; only the D_ symbol is raw |
| D_001FF440, D_001FF4C0 | the same | none |
| D_0034DEF0 | `__construct_array(p, ctor, dtor, 0x5490, 6)` in func_0034DFA0 | none |

These destructors are called only by the exit-time global destructor chain or when a constructor throws (the game
is built with exceptions off and never leaves main). If either ever ran, `mips_resolve` would stop on the raw
address. Truly unreachable in play; listed so the next audit does not rediscover them. Fix prepared: section 7.

## 6. Where the three unlinked classes are placed (stage set data, 2026-12-20)

Tool: `tests/mem/setscan.py PSDATA_BIN assets/extracted/oneps2/unpacked CLASS...` (walks every `area_X.set`; slow on
the HDD, minutes). Format, from the data and `func_001F84C0` (`e->id == s->id`, src/gameplay/s3_func_001F84C0.cpp):
a set file is `{u32: object count in bits 8..23, ..}` + at 0x10 `count x {offset, size}`; each object record holds
its class id at +4, the id stored at +0x44 of the class record. 879 set files, 45 stages, 25,023 objects; all but 2
objects use an id of the class table. Stage number -> stage id as tests/stage/stage_pad.py (all 45 stages map).

| class (id) | stage | stage id | areas (objects) |
|---|---|---|---|
| ENM_KILLERBEE (0x20000013) | stage121 (night, SNW) | 0x36 | A x4, C x15 |
| | stage136 (night, EUC) | 0x41 | A x4 |
| | stage146 (night, CHN) | 0x47 | A x1 |
| | stage151 (night, PTR) | 0x48 | A x6, B x5, C x2 |
| | stage161 (night, SEA) | 0x4E | A x4, B x4, C x3 |
| | stage171 (night, EGB) | 0x54 | A x3, C x6 |
| | stage172 (night, EGB) | 0x55 | E x2 |
| ENM_EGG_TYPHOON_NIGHT (0x20000020) | stage075 (day, EGB) | 0x2E | B x6, C x7, D x14 |
| BOSS_EGGBEETLE (0x20000024) | stage075 (day, EGB) | 0x2E | B x1, C x1, D x1 |

So the three classes are live game content: seven Werehog stages and the Eggmanland day stage. None of the gate
stages (DR, 0x12, 0x3C = stage131) places them, which is why no run has hit the unlinked factories.
Six classes are placed by no stage: GIM_COMMON_FLOOR3, GIM_SONIC_COLLISION2, GIM_EVIL_COLUMN, GIM_EVIL_BAR,
GIM_EVIL_BREAKABLE, GIM_EVIL_NEEDLE3 (reachable only if created by code).

### 6.1 Test runs for b192p (no new pad file: the generator covers every stage id)
```
python3 tests/stage/stage_pad.py 0x36 -o build/run_cls/s36.pad     # stage121: 4 Killer Bees in the first area
python3 tools/input/run_script.py build/run_cls/s36.pad build/gdi/disc.gdi --out build/run_cls/s36 --wall 2400 --png-every 600
python3 tests/stage/stage_pad.py 0x48 -o build/run_cls/s48.pad     # stage151: 6 in the first area (second sample)
python3 tests/stage/stage_pad.py 0x2E -o build/run_cls/s2e.pad     # stage075: Egg Typhoon (night) + Egg Beetle
```
Pass = no `GAME: computed call to PS2 code 0037c140 / 0037c1e0 / 0037c220 / 004a5540 / 004a5620 / 004a5660 /
004d7790 / 004d77f0 / 004d7830 not linked` line, and (ENM overlay stages) no fault after the enemy appears.
Limits, not verified here: whether an object's class functions run when its area loads or only when the player
comes near it. Stage 0x2E has its objects in areas B-D only, so the default pad (countdown + 30 s forward) may end
before area B; if the serial shows no creation, lengthen the run (`--run-fields`) or treat a clean load as
inconclusive. On a build without the strided_run fix, the same runs are the reproduction of the fault.

## 7. Prepared fix for 5.2 (destructor pointers)
`build-mem/completeness/gamelink_dsym_code.patch` (tools/gamelink.py, on top of the batch2 tree; `patch -p1
--dry-run` clean; Python syntax checked; gamelink NOT run):
- syms.ld: a `D_<code address>` with no `func_` symbol takes the member its unit defines for that address
  (`defmw[a]`, e.g. `_ZN11CD_000E2FD0D1Ev`) instead of the raw PS2 number. The objects exist for all five
  (build/game/nmcache.pickle: families/dtor_trivial_nonvirtual.cpp.o, w7_dt_nv_body_delete_*.o,
  w1_auto_nv_c0_oo_88.cpp.9.o); three were dropped from the ELF only because nothing referenced them.
- report.txt: new `rawcode D_XXXXXXXX` rows for any known function start still left as a number, so the gate can
  show them (trapgate does not read them yet).
Expected after a link: `grep -c "^_D_00[0-6].* = 0x" build/game/syms.ld` drops from 6 to 1 (D_00681890 = strcmp,
which resolves through game_funcs).

## 8. Not covered by this audit
- Whether set objects are created at area load or by distance (decides how long the test runs of 6.1 must be).
- The call site of the class record's third callback (+0x50).
- Function pointers computed arithmetically at run time (table index + base formed in separate functions): not
  findable statically here; the `data?` rows of section 3 (144) are the residue.
- A fresh `build/game`: every number is from the 2026-12-14 local build, re-checked on the b190p ELF only for 3.1.

## 9. The class record's first and third slots have no caller; other walked tables (2026-12-20)

**Callers of the class table.** The table address is formed by exactly one function, `func_001F84C0` (lookup by id).
Its only caller is `func_001F8480` (called once, from `func_001F6F60` at 0x1F7088), which does
`lw v0, 0x4C(v0); jalr v0` and drops the record pointer. Nothing else can reach a record:
- no main-data word points at a record (the 5 words with values in the table's address range are 0x7C0000,
  0x7C0017, 0x7C007A, 0x7C0400: numbers, not record addresses);
- no overlay calls `func_001F84C0` / `func_001F8480`, forms a table address, or holds a data word into it (all 11);
- the table is out of gp-relative reach.
So only slot +0x4C (`*_Construct_New`) is ever called. Slot +0x48 (a second creator, e.g. func_0041D330: allocate
0x1B0 bytes and construct) and slot +0x50 (the `return 0` leaves) are dead data on the PS2 as well.
Consequences: section 3.1(b) is downgraded from medium to unreachable; the real fault of 3.1(a) is slot +0x4C of the
three classes (func_0037C1E0, func_004A5620, func_004D77F0), reached through func_001F6F60 when a set object of that
class is created. The strided_run fix also links the dead slots (66 leaves, three +0x48 creators): harmless, a few
hundred bytes plus the creators' closures; they could be excluded later to save code if RAM gets tight.

**Every other walked table.** `tests/mem/strided_tables.py` runs gamelink's own `walked_tables` over all 25,809 linked
functions and compares the old `strided_run` with the one now in the batch2 tree:
- 888 (base, stride) pairs are walked; 30 of them hold function-pointer columns.
- The new rule adds pointers in 26 of the 30 (772 in total), but every one of them outside the class table was already
  linked through another rule (vtables, function-table runs, direct calls).
- The class table 0x7BFE10 is the only table where it adds functions the 2026-12-14 link lacked: exactly the 75 of
  roots_class_table.txt (checked equal with the batch2 function).
So no other strided table has the NULL-hole / overlay-stop gap, and the patch changes the link by those 75 only.
Not checked: the b192p ELF itself (not fetched; the Deck is closed). After fetching: `sh-elf-nm` must show
func_0037C1E0, func_004A5620, func_004D77F0 and e.g. func_0032BB70.
