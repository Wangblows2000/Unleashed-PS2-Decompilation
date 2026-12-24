# Hot translated game functions, Dragon Road stage play (candidates for native SH-4 replacement)

Scope: PS2 game functions (func_XXXXXXXX, translated by mips2c / bin2asm or compiled from the decomp). Platform, KOS and
render-kernel code (dc_vu1*, dc_sd_*, vu1n_*, ta_iv_*, dc_gs_*, gs_*, dma_run, xfer_*, build_state, vram_copy ...) is excluded.
Written 2026-12-20 on tex-b57. Measured data only; "est" marks anything not read from a profile.

## Sources (all symbolized here with tools/prof/symbolize.py, sh-elf-nm from /opt/toolchains/dc)
| tag | run | ELF | window used |
|---|---|---|---|
| **w11** (primary) | build-deck/b190pdr/serial.txt (b190p, Deck run copied into this tree, DR Act 1, tests/stage/dragon_road_a1.pad) | build-deck/b190p/unleashed.elf | PROF window 11 = ledger gameplay window, 94 frames, 106.1 ms/frame. The serial is cut inside window 11 (no `PROF E`), 9943 samples: used as is |
| w9-10 | same run | same ELF | countdown tail / run-in: 210 frames, loads still in it, so per-frame figures are inflated and noisy; only a cross-check |
| b49d | build-deck/b49d_dr/serial.txt (b49, pre-native, DR) | build/prof_b49d.elf | windows 11-14; the run was in a load / page-in stall (10 frames in 29.7 s), so only the ORDER of game functions is useful, not ms/frame |
| dr4 | build-sched/run_dr4/serial.txt (b49-era opt4) | build-sched/opt4/opt4.elf | windows 5-8, mostly pre-play; used only to see softfp / memset |
| cited | `b57 / g55 / g67 / g75 / b105 DR PROF` numbers quoted in src/platform/dc_gamefast.c, dc_csdfast.c and build-plan/nonrender_plan_b94.md | (builds no longer on disk) | pre-native ms/frame of the functions that were then replaced |
Not available on the laptop: any g151+/b1xx PROF output other than b190p (b191p has an ELF but no run).
Percent = share of busy (non-idle, non-sqcheck) samples, symbolize.py's `%`. ms/f = samples * 1000 / 997 / 94 frames.

## Headline
- Translated game code is small in the current DR profile. In w11 every function with a PS2 address sums to **about 10.2 ms/frame
  of 106 (about 10 % of samples)**: CSD/HUD 0x28xxxx 2.33, task tree / heap / timer 0xD-0x10xxxx 2.17, NN draw prep
  0x51-0x53xxxx 2.18, Havok + anim 0x54-0x66xxxx 1.17, KeyTable / Havok world 0x1Fxxxx 0.52, NN motion 0x39xxxx 0.38, softfp 0.21,
  other 1.24. Platform (VU1 / GS / TA path, paging) is 65 %, "decomp"-class generated render code 27 %.
- Most of the previous top game functions are already native (section B). 14 natives still sum to about 5.3 ms/frame in w11.
- No function with a PS2 address below the ~0.09 ms/f cut-off is Squirrel (SQVM_Execute), KeyTable sort, string / hash, sound
  or enemy AI in w11. SQVM_Execute, memcmp / strcmp, sprintf are each under 0.1 ms/f; the old 1FF820 bitset-compare map,
  Havok broadphase, ray casts and CRI locks were the hot items of b49-b105 and have been replaced.
- Consequence: the remaining translated-game wins are many small CSD / NN functions (0.1-0.4 ms/f each, about 2.5 ms/f for the
  top 12 of section A), plus per-call overhead of the natives themselves. A 33 ms frame cannot come from game-function
  replacement; the translator workstream should treat section A as a bounded 2-3 ms/f item.

"Native?" legend: **N** = native wrap in Makefile GAME_WRAPS (dc_gamefast.c / dc_gamecut.c / dc_csdfast.c / dc_drawsub.c /
dc_nnmat.c / dc_hkasample.c / dc_cridtr.c / dc_gamefast_gc.c), **A** = src/game/asm_c unit replacement (compiled like a
translation, still counted as the func_ name), **-** = translated original.

## A. Not native, ranked by w11 self time (ms/f, % of busy samples)
| # | function | w11 ms/f (%) | other | subsystem | decomp file | caller context (PR attribution) | native-replacement idea | risk |
|---|---|---|---|---|---|---|---|---|
| 1 | func_0028A380 | 0.41 (0.4) | w9-10 0.21 | CSD UI: per-node vertex / transform build for one cast | gameplay/s12j_func_0028A380.cpp (130 lines) | gf_csd_tree 22 samples, itself 14 (node walk native in dc_gamefast.c 289BA0 / 289F10) | native C beside dc_csdfast.c 28A0A0: inline 28D690 / 28DA40 / 28D8F0 matrix-stack helpers and 28F730 / 28F7B0, keep float op order | med: float exactness (host test th-csdfast pattern) |
| 2 | func_001139B0 | 0.16 (0.2) | w9-10 0.55; b49d 79 samples | task / game object test: `k != 8 && func_005160C0(this+0x160, t->p->m->f, D_00872CAC->v7()) == 0x10` (visibility / bounds class test) | gameplay/s9_func_001139B0.cpp (11 lines) | func_00113570 15 | native wrap with 5160C0 inlined (it is the NN bounds classify; see #9); the v7 virtual call stays computed | low |
| 3 | func_0028D690 | 0.16 (0.2) | w9-10 0.24 | CSD matrix stack: translate top by (x, y) | gameplay/t86_func_0028D690.cpp (17 lines) | func_00280F70 12, func_0028A380 2 | inline into native 280F70 (#7) and 28A380 (#1); standalone wrap not worth the call | low |
| 4 | func_005157C0 | 0.14 (0.1) | 1596 B asm unit | NN draw prep: matrix / bounds build from a node | asm/asm_func_005157C0.cpp (bin2asm, 615 lines) | self 11; callers 5165D0 / 518B00 chain | bin2asm unit: mips2c translation + hand pass (VU0-style 4x4 ops through SH4ZAM) | med: VU0 state it leaves behind (dc_drawsub.c leaves "the VU0 register file as the translation leaves it") |
| 5 | func_00537CF0 | 0.14 (0.1) | w9-10 0.24 | draw: write GS packet header into DMA chain entry (`t1[2]=0x3000`, tag 0x11000000) | unsorted/w15_func_00537CF0.cpp (80 B) | func_00536110 13 | inline into a native 536110 / next to the existing 537B60 wrap (dc_gamefast.c) | low |
| 6 | func_0028AA10 | 0.13 (0.1) | w9-10 0.11 | CSD: sprite quad build (calls 28BCD0, 28C280, 28F6D0, 28F7B0) | gameplay/v01_func_0028AA10.cpp (74 lines) | itself 6, func_0028A380 1 | fold into #1 | med |
| 7 | func_00280F70 | 0.10 (0.1) | w9-10 0.44 | CSD: per-scene element update (push / pop 28D560 / 28D5D0, 28D690, 28DB90, 28DD60) | asm/asm_v07_func_00280F70.cpp (asm, 235 lines) | itself 6, func_00287070 2 | native with the matrix helpers inlined (they are already native-callable) | med: asm fallback unit, long |
| 8 | func_00287070 | 0.12 (0.1) | w9-10 0.22 | CSD: scene frame step (calls 280F70, 2896A0, 53A030) | asm/asm_func_00287070.cpp (asm, 409 lines) | itself 8, func_00284150 3 | together with #7 as one CSD scene walk | med |
| 9 | func_00518000 | 0.12 (0.1) | w9-10 0.32; b49d 44 | NN math: vec3 subtract `p0 = p1 - p2` | families/w20_h_00518000.cpp (52 B) | not attributed (called from NN code) | inline at hot callers (5165D0, 521160 chain) or one SH4ZAM vec op; wrap overhead beats the body | low |
| 10 | func_005165D0 | 0.10 (0.1) | | NN draw prep: node transform (calls 5157C0, 5160C0, 516800, 516C70) | asm/asm_m06_func_005165D0.cpp (asm, 165 lines) | func_00518B00 3, ds_tree 1 | natively with #4, #9, #11 as one "node matrix + bounds" group | med |
| 11 | func_005169E0 | w9-10 0.11 (b49d 86 samples, 0.4 %) | | NN draw: matrix compose + bounds (5182E0, 51A0B0, 519A10-D90, 5184C0, 516C70, 5160C0) | gameplay/t95_func_005169E0.cpp (33 lines) | draw submission | native next to dc_drawsub.c, whose matrix leaves are already inline | low-med |
| 12 | func_0028B220 | 0.10 (0.1) | w9-10 0.18 | CSD: keyframe track evaluation (Track{mode,n,keys}, 28BCA0 / 28B610 / 28B590 / 28B850 / 28BF40) | gameplay/m08_func_0028B220.cpp (74 lines) | func_0028A0A0 (native) 8: the native channel evaluator calls the translated 28B220 | move into dc_csdfast.c next to 28A0A0 (same data) | low-med |
| 13 | func_0028CA20 / func_0028C2D0 | 0.11 / 0.11 (0.1 each) | dr4 0.05 each | CSD: scene node draw state / texlist (28C0A0 native calls them) | gameplay/t105_func_0028CA20.cpp, t85_func_0028C2D0.cpp | itself 7 / 8; 28C0A0 2 | extend the existing 28C0A0 native to inline both (it already inlines 28C150 / 28C200) | low |
| 14 | func_00538270 | 0.13 (0.1) | dr4 0.06 | draw: store two s64 into a 16-byte GS packet slot `e->a, e->b` | gameplay/t34_func_00538270.cpp (3 lines) | func_00525760 4 | inline into the 525760 / 525A30 natives; 20-byte function, call cost dominates | low |
| 15 | func_001F3360 | 0.10 (0.1) | | Havok: CCollisionFilter thunk (`getFilter` chain) | (bin2asm unit, no decomp file) | __wrap_func_00587280 7, itself 2 | native 587280 only collapses the common filter; fold the remaining filter classes | low-med |
| 16 | func_00528C40 | 0.10 (0.1) | dr4 0.02 | NN skin / mesh draw prep | asm/asm_s12i_func_00528C40.cpp (asm, 2692 B) | itself 6, func_00521B10 3 | unit with 521B10 (distance / cull): mips2c + SH4ZAM | med |
| 17 | func_0052AAC0 | 0.10 (0.1) | | NN material / packet helper of the native 52AF30 | asm/asm_func_0052AAC0.cpp (asm) | itself 5, __wrap_func_0052AF30 2 | inline into dc_nnmat.c | low |
| 18 | func_00688688 + func_00688B18 | 0.11 + 0.10 | dr4 0.04 | EE soft-float float->double / double mul (src/game/asm_c/softfp_*, already SH-4 C) | asm_c/softfp_extendsfdf2_00688688.cpp, softfp_muldf3_00688B18.cpp | func_0028BCD0 4, func_00521160 3, func_00392320 1 / func_00392320 5, func_00521160 2, func_00521B10 2 | these callees are already native (A); remove the double math in the CALLERS (28BCD0 curve eval, 521160 projection, 392320, 521B10): float-only variants, bit-identical only if the double result is rounded back to f32 the same way | med-high: EE double rounding, needs per-site proof |
| 19 | func_00538210 | 0.19 (0.2) | w9-10 0.11 | draw: append a GS packet to the packet buffer | gameplay/s19_func_00538210.cpp | itself 14, __wrap_func_0052AF30 2 | already A (asm_c/gs_qcopy_00538210.cpp: 4 word loads / stores per qword); next step: let the draw callers write straight to the TA path instead of the packet buffer (VIF -> TA direct, render workstream) | the remaining cost is the packet copy |
| 20 | func_0015B810 | 0.39 only in w9-10 (b49d 168 samples, 0.8 %, 7194 B) | w11 below cut-off | unidentified object update (calls 15B5A0, 67DB18, EE double lib); asm fallback unit | asm/asm_m09_func_0015B810.cpp (asm, 471 lines); callers in t01_func_0015C0A0 / t09_func_0015C110 | not in w11 top | not hot during steady play; re-profile before spending time | high effort, low value now |
| 21 | func_00551310 (+ 5517A0, 5516E0, 551670) | w9-10 0; b49d 140 samples (0.7 %); b84 PROF 0.74 ms/f DR (build-plan/nonrender_plan_b94.md) | | Havok hkPoolMemory garbageCollect | (bin2asm, no decomp file) | via func_001F0DB0 from MActionSonic update | already throttled 1 in 16 by dc_gamecut.c (wrap 1F0DB0); a native collector would cut the remaining 1/16 cost only | low value |
| 22 | func_00167780 | b49d 86 samples (0.4 %) | w11 0 | MSL map<u32,..> find node walk | families/w2_msl_tree_find_u32.cpp | func_00167170 (parameter-set lookup, native in dc_gamefast_gc.c) | already covered through 167170; no action | - |
| 23 | func_000FEA60 | w9-10 0.27 (b49d 49 samples) | | timer-owner tree helper | (callers: many gameplay t64 / s18 / h2 units) | func_00109E00 (native, 0xFEA60 inlined for the no-expiry case) | covered when 109E00 takes the native path; remaining calls from other owners | low |
| 24 | func_000FDDD0 | w9-10 0.19 (b49d 53 samples) | | string / iterator helper (P4Str, begin / end compare) | gameplay/p4_func_000FDDD0.cpp | game string handling | only if a profile shows a hot caller | low |

## B. Already native, still among the hottest game functions (verify, shave call overhead, or merge into larger units)
| # | function | w11 ms/f (%) | other | subsystem | decomp / source | caller context | native | further idea | risk |
|---|---|---|---|---|---|---|---|---|---|
| 25 | func_000E48A0 (`__wrap_func_000E48A0`) | 1.31 (1.3) | w9-10 1.05; cited b57 1.09 self | task tree walk (update / start / destroy of every TObject, virtual calls) | gameplay (asm fallback src/asm/asm_func_000E48A0.cpp); dc_gamefast.c:57 | main loop func_000D8D70 / 4F70, recursion 90 | N (dc_gamefast.c) | the cost is the megamorphic virtual calls (resolve memo) and the touched task objects (cache misses): batch tasks that have an empty update, or cache a flat "live task" array rebuilt when flags change | high: ordering and the destroy / start side effects |
| 26 | func_00611EC0 (hkp3AxisSweep::castRay) | 0.68 (0.7) | w9-10 0.32; cited g75 0.76 self | Havok ray casts (player / path probes) | bin2asm; dc_gamefast.c:1114 | Sonic respawn probe, CObjForwardPath | N | skip casts whose result is unchanged (needs game-policy approval: not exact) | high |
| 27 | func_0028C0A0 (CSD scene update walk, 28C150 / 28C200 inlined) | 0.44 (0.4) | w9-10 1.38; cited g67 28C200 0.23 + 28C150 0.10 + 0.07 | CSD UI draw state | gameplay; dc_gamefast.c | scene vfunc +0x24 | N | inline 28CA20 / 28C2D0 (A #13) | low |
| 28 | func_00167170 (parameter-set lookup up the parent chain) | 0.43 (0.4) | w9-10 1.00 | object parameter lookup (map<u32, any>) | asm/asm_func_00167170.cpp; dc_gamefast_gc.c | func_00167510 40 (every call) | N | memoise per (set, key) with an epoch bumped by the setter, as dc_csdmemo.c does for scene keys | med: needs all writers hooked |
| 29 | func_00525A30 (GS point / sprite packet build) | 0.41 (0.4) | w9-10 0.51; cited g75 0.27 | CSD sprite / 2D draw | asm_c/m2c_csd_sprite_00525A30.cpp | 525760 chain (sprite batch) | A + N | write the TA vertices directly instead of GS packet bytes (render workstream) | med |
| 30 | func_00537B60 (DMA packet close) | 0.38 (0.4) | w9-10 0.46; cited g75 0.26 | draw: close the current DMA chain per packet | bin2asm | 5 draw callers | N | goes away when the VIF -> TA path replaces the chain (render workstream) | - |
| 31 | func_0039BAD0 (NNOptMotionObject pose sample) | 0.38 (0.4) | w9-10 0.56; cited b105 0.48 for 0x39A000-0x39BFFF | Sonic NN pose sampling | bin2asm | player model each frame | N (P10) | batch the channel groups with SH4ZAM, or sample every 2nd frame (policy, not exact) | med / policy |
| 32 | func_000D28B0 DisplayerBase_vfunc01 (`__wrap_DisplayerBase_vfunc01`) | 0.38 (0.4) + DisplayerList_vfunc01 0.14 | w9-10 0.13 | displayer draw dispatch with the graphics policy (particles / decorations) | gameplay/DisplayerList_vfunc01_000D2E10.cpp; dc_gfx_policy.c | draw list | N (policy wrap) | precompute the per-owner class decision once per owner instead of per call | low |
| 33 | func_0028A8B0 (CSD vertex colour tint) | 0.37 (0.4) | w9-10 0.24 | CSD UI | gameplay/t92_func_0028A8B0.cpp | func_0028A380 chain | N | already 16-bit-lane integer; only a per-frame skip (not exact) would cut it more | - |
| 34 | func_00509500 + func_005096A0 (texture-swap list lookup) | 0.34 + 0.18 | w9-10 0.52; cited g75 0.28 + 0.21 | NN texture swap lists (10 / 16 callers) | gameplay/p5_func_005095F0.cpp family | draw prep | N | per-frame memo by (list, key) | low-med |
| 35 | func_001F7B00 (per-task switch-state step) | 0.28 (0.3) | w9-10 0.19; cited g67 0.29 + 0.31 leaves | task update (many tasks) | asm/asm_func_001F7B00.cpp | task walk 0xE48A0 | N | merge with the task walk (#25) as a direct call | low |
| 36 | func_00587280 (hkpWorldRayCaster::addBroadPhaseHandle) | 0.26 (0.2) | w9-10 0.13 | Havok ray hit path | bin2asm | 611EC0 | N | with #15 | low |
| 37 | Matrix4_Multiply (func_005184C0) | 0.25 (0.2) | w9-10 0.13; cited g67 0.32 | NN / CSD matrix multiply (VU0 macro code) | asm; dc_gamefast.c:450 | everywhere | N | SH4ZAM mat mul if exactness (fp-contract off, MIPS operand order) can be proven | med |
| 38 | func_0062F5E0 (hkpMoppLongRayVirtualMachine walk) | 0.23 (0.2) | w9-10 0.13 | Havok MOPP ray | bin2asm | 611EC0 | N | - | - |
| 39 | func_00109E00 (timer-owner tree update) | 0.22 (0.2) | w9-10 0.57; cited g67 0.25 + 0.19 + 0.14 | game timers | gameplay/t01_func_00109E00.cpp | MActionSonic update | N | fold the remaining 0xFEA60 callers (#23) | low |
| 40 | func_002896A0 (CSD scene frame update, getters inline) | 0.18 (0.2) | w9-10 0.63 | CSD UI | gameplay | HUD update | N | halved by dc_gamecut.c (HUD every 2nd steady-play frame) | - |

Also native and below 0.15 ms/f in w11 (not ranked): 363200 (CIdPostOffice, 0.13), 1F9760 (vec3 copy, 0.14), 52AF30 (NN material,
0.12), 5465C0 / 5469F0 / 547380 (Havok wavelet, night only), 5D46C0 / 636AB0 / 60A860 / 60C890 / 60CB60 (Havok broadphase and
integration; each cited at 0.35-2.2 ms/f before replacement), 1FF820 / 1FF1D0 / 1EF830 (KeyTable bitset map and pair filter,
cited 5.4 ms/f for the 1FF820 / 1FF940 / 2003A0 group before replacement).

## Not game code but looks like it in the profile (do not assign to the translator workstream)
- "decomp"-class names with 0 bytes and no PS2 address: dc_sd_nc_PIv 3.4 %, vu1n_p2_S2 2.5 %, vu1n_ta_iv_s 2.5 %, dc_sd_match_p 2.1 %,
  vu1n_p3kv_S 1.4 %, dc_sd_p2_PIv 0.8 %, vu1n_p2_S1 0.7 %: generated VU1-microprogram translations (src/pvr, tools/vu1c), render workstream.
- platform natives that serve game calls: dc_vm_peek 1.5 % (ANON peek), __wrap_func_000E48A0's callee set, sd_try / sd_near / sd_c7a466da.
- func_0067ECC8 (EE memset, dr4 2.1 % pre-native): now `__wrap_memset` (SH4ZAM, dc_memfast.c); memcpy 1.26 ms/f in w11 is the same path.

## b194p re-check (2026-12-20, ws-render; build-deck/b194pdr/serial.txt + build-deck/b194p/unleashed.elf of the tex-b57 tree)
- Window 15 (33 rendered frames in 10 s, 9,865 busy samples): functions with a PS2 address = 1,507 samples (15.3 %) over
  435 functions; 367 of those samples are native wraps already. >= 10 samples each: 657; 4-9: 358; < 4: 492. Windows 11-16:
  1,128-1,333 samples (12-14 %).
- The profile's "decomp" class is 24 % (2,397 samples), but 1,259 of them have no PS2 address: generated VU1 kernels and
  memcpy (dc_sd_ncf_PI 511, vu1n_ta_iv_s 136, dc_sd_p2_PIv 127, vu1n_p2_S2 86, memcpy 74, ...). Not game code.
- strcmp: the `PROF SC` table counts CALLS per caller (func_0010C6C0+52 2,590, func_00167E80+42 1,800, func_002859A0 1,209,
  func_00285930 1,154 per 10 s), not samples. Self time in window 15: strcmp 4 samples, func_0010C6C0 3, func_00167E80 1,
  func_002859A0 1. No string lookup is worth a replacement.
- The one function >= 1 %: func_006093C0 (hkp3AxisSweep update from float AABBs, 5,280 B MW -O0): window 11 8 samples,
  12 6, 13 47, 14 133, 15 120, 16 122 (3.6 ms per rendered frame in 14-16). Now native: `__wrap_func_006093C0` in
  dc_gamefast.c (quantise each bound as the original, then the three axes with the 0x60A860 code), `GAME_WRAPS +=
  func_006093C0`. th-gamefast `93c0`: 6,000 updates, 3,095,579 pair calls, 8,116 out-of-range / non-finite bounds, 0
  mismatches against the translation (handles, lists, call trace, v0); 6 negative controls. Not measured in game yet.
- Next by self time in window 15, all <= 0.2 %: func_00168CF0 21, func_004C9A50 17, func_0016EF40 17, func_001DAEC0 17,
  func_00418300 16, func_00538210 15, func_005187D0 15, CSonicStatePluginWater_vfunc02 15. `_cold_end` 47 samples
  (PR func_00161D50 29) is code outside the symbol table (cold pages), not attributed.
## b194p translated-code pass (2026-12-20, ws-xlate; same serial and ELF, all PROF P samples)
- Cold-page boundary, not codegen: of 28,113 samples in `.cold` code, 28.3 % land on a function's first instruction
  and 25.1 % on the instruction after a call returns (the halfword at PC-4 is jsr/bsr/bsrf); in `.text` 5.9 % and
  5.2 %. The ~42-point excess (~11,900 samples, ~7 % of all CPU, on top of l2_get's 6.6 %) is where execution
  enters or returns into a cold page (TLB refill / page-in; the sample lands on the faulting PC). Window-15 examples:
  func_001C7480 97 samples all at entry (body 0), func_001DAEC0 83/0, func_001C8340 82/0; func_00516C70's body
  samples sit after its jsr instructions. Owner: the paging workstream (placement, page size / UTLB reservation).
- Bodies: the GCC output of the hottest translated functions has no dominant waste pattern. Visible costs: EE float
  semantics around div.s (divisor exponent test through FPUL, result saturation; exact, docs/ABI_AUDIT.md class 8),
  16-byte frame realignment (4 shifts) only where frame_plan needs it, t0-t3 on the SH-4 stack only for wider rows.
- func_0067EB10 (PS2 libc memcpy, 439 samples over the run in its unaligned byte loop): now the sdk_map alias
  dc_ps2_memcpy (src/platform/dc_ps2mem.c, th-ps2mem).
- Method: bucket every `PROF P` pc by .cold/.text range, nm function starts and the halfword at pc-4 (script in the
  ws-xlate commit message of this section).

## Where the game code's time goes (hw-game 2026-12-23; cache simulator, hw-strip2 788b608b6, ms per update, frame skip off)
By call tree of the raw traces (`trace=3`), renderer, VU1, KOS threads and interrupts excluded. I / D = cache stalls; uncached reads ~0.

| area | Dragon Road (issue / latency / I / D) | night 0x3C | tutorial (3 updates) |
|---|---|---|---|
| model draw preparation (0x51-0x53xxxx, 0x0D9xxx) | 7.7 (2.6 / 1.0 / 1.9 / 2.1) | 6.3 | 11.2 |
| physics (Havok 0x54-0x66xxxx, broadphase, ray casts) | 5.8 (2.1 / 1.1 / 1.5 / 1.1) | 3.9 | 15.1 |
| HUD (CSD 0x28xxxx and its callers) | 3.9 (1.4 / 0.7 / 0.6 / 1.2) | 2.3 | 7.8 |
| tasks, timers, lists | 2.5 | 1.8 | 3.0 |
| stage objects, player, camera | 2.5 | 2.0 | 3.1 |
| libraries (division, strings, softfp) | 1.9 | 1.9 | 3.3 |
| memory copies | 1.0 | 1.4 | 1.5 |
| Havok animation decode | 0 | 1.9 | 0 |
| rest | 1.1 | 1.1 | 2.0 |
| **sum** | **26.5** | **22.7** | **47.0** |

The translated part is 13.3 ms in Dragon Road (issue 4.1, latency 1.7, I 4.2, D 3.4), 11.1 at night; no single function there is above
0.75 ms, so the rest is cache layout and many small functions. Replaced on this branch (each exact against the translated original,
negative controls included): CSD redraw only on a real change and the whole cast draw (th-csdscene, th-csdplace), texture-swap list memo, scene
lookup sets and free filter, wavelet decode kept between updates (th-hkachunk), task walk, displayer walk (th-displist), pair filter, `__ctzsi2`,
memcpy below 256 bytes (memfast_eq), Matrix4_Multiply (mat4_eq; 464 -> 266 instructions, 930 -> 348 bytes).
Answered in place only since fa69ae817: "may update" of the task walk (func_001F7B00, func_000D51A0), DisplayerBase_vfunc01 in the displayer walk, and the
ray caster's collision filter (func_001F3360, older code). Before, they compared the vtable word with the PS2 address, but `make_psdata.py --fnptr` has put
the linked address there: every call went out of line. **A code pointer read from game data must be compared with the linked symbol** (`GF_IS` in
dc_gamefast.c; the PS2 address only as a second case), and a host test must hold linked addresses in its vtables and count the out-of-line calls.
The CSD redraw rule on the console's rounding (toward zero): the original's y = y / aspect * aspect loses about one last-place unit of y a
redraw (2.7e-5 pixels on a 448-line screen); the native draws once and does not creep. th-csdscene runs that mode too.
Trap found there: with FPSCR.SZ = 1 a register-to-register FMOV also moves a pair (odd numbers name XD registers), not one float.
Not worth it: dropping the dead VU0 register stores (0.06 ms).
Largest rest: ray casts (func_00587470 tree 2.1 / 2.6 / 4.7 ms, native walks inside), sweep and prune 0.8 (3.3 in the tutorial, native), packet builders
0x537B60 / 0x537D40 / 0x538210 0.75, func_0061EFE0 1.0 in the tutorial (translated), 64-bit timer divisions 0.3, I-misses of the translated code ~4.

## Physics, other game logic, sound + kernel: what can be saved (hw-logic 2026-12-23)

From the hw-top run (PROF=1 disc; ms per update, Dragon Road / Eggmanland day / Chun-nan night / tutorial). The blocks are
flat: physics is 713 functions, other logic 2614, none above 0.7 ms. About half of the cost is cache lines, not instructions.

Not on a console disc: the profiler itself (prof_isr, pump, serial output, add_hex: ~1.2 ms) and most of the 360 exceptions
an update (176 serial, 85 profiler timer: ~0.7 ms). So ~1.7-2 ms of the table's "diagnostics" and "KOS + interrupts" are the
measurement. The on-screen perf line (dc_hud.c vbl, 0.4 ms) was filed under sound.

| # | What | Cost now | Estimated saving | State |
|---|---|---|---|---|
| A | CRI server: DTX exchange 0x6B8F98 (20 x), its cache purges and set-DMA layers; GetChunk's lock pair inside the held lock (162 x) | 0.68 | 0.35-0.45 | done |
| B | data lines missed one by one in walks over ~500-800 objects: tasks 0xE48A0, timer owners 0x109E00, CSD nodes 0x28C0A0, 48 voices x 2 in the IOP sound thread, switch boxes 0x363200: the next line is fetched meanwhile | 0.55 of misses | 0.2-0.35 | done |
| C | CRI server tick 0x6B4888: 32 handle steps (162 x) whose lock pairs are pure: one | 0.23 | 0.17 | done |
| D | 0x363200's 128-id loop: a group of 32 ids with no bit and no hit is skipped | 0.05-0.16 | 0.04-0.13 | done |
| E | perf line: uncached 32-bit VRAM writes, ~2075 a picture (store queues are not free in an interrupt) | 0.4 | 0.15 | open |
| F | AICA position reads: 25 us settle after another channel's ENVX poll. Parking the monitor on the stream would make every ENVX poll a fresh select, which real hardware may answer late (voices never freed) | 0.25 | 0.2 | not done: hardware risk |
| G | 0x61EFE0, closest feature of two convex shapes (13 / 9 / 6 / 33 calls): 6.2 KB of translated code with every address in a stack frame, three quarters of the code cache per call; the native (dc_gskfeat.c) is 3.4 KB | 0.22, tutorial 0.64 | 0.1, tutorial 0.3 (estimate) | done, not timed |
| G2 | the rest of that cluster (0x6220A0, 0x59AC20, 0x59F660, 0x55C830, 0x5826C0, 0x568BE0 ...) | 0.7, tutorial 1.9 | 0.05-0.1 each at most | open |
| I | particles 0x1054A0: ~20 data lines missed per particle, 82 particles | Eggmanland 0.54, elsewhere 0.05-0.12 | Eggmanland ~0.2 | open |
| H | the player's ray casts and proxy steps: all distinct calls, nothing is done twice | - | 0 | checked |

## Method notes / caveats
- Self time only. Inclusive cost of a caller chain (e.g. the HUD update path, 3.4 ms/f DR after the b97+ natives per
  build-plan/nonrender_plan_b94.md) is larger than the sum of its leaves; the PR-based caller table is exact only for leaves.
- w11 is one 10 s window (94 frames, a cut serial); at 106 ms/frame, 1 sample = 0.011 ms/f, so entries under 0.15 ms/f
  are +-30 %. Re-run symbolize.py on the next DR PROF before sizing any single entry.
- b49d / dr4 are pre-native and not stage play; they are here only to show which game functions were hot before the natives.
- Command: `PATH=/opt/toolchains/dc/sh-elf/bin:$PATH python3 tools/prof/symbolize.py SERIAL ELF --windows 11 --top 150 --callers 150`
  (append a `PROF E 11` line to a copy of the serial when the last window is cut).
