# Dreamcast controller prompts (build time)

Owner: buttons workstream. Code: `assets/tools/buttons/`, tests `tests/buttons/`, scratch `build-buttons/` (git-ignored).
No game data is tracked: `prompts.csv` holds only original-file sha1s, rectangles, glyph cells and button names.

## How the game draws prompts (found by content, not by name)
- **Icon textures** (SVR): PS2 face-button discs (dark bezel + coloured symbol), L1/R1 caps, START, D-pad, left
  stick, drawn by the original UI code (sncp/csd scenes) from fixed texture rectangles.
- **Font glyphs**: message tables are `.fco` (cells of u32 glyph codes, code - 10 = glyph index, 0 = line break)
  with a per-table `.fte` atlas (UV boxes into `<stem>_NNN.svr`). The PS2 symbols ○ □ △ × are ordinary glyphs of
  that atlas (white + alpha, tinted by the run colour); "L1"/"R1" are the letter + digit glyphs. Glyph ids are
  per table (e.g. ○ is glyph 3 in the English tutorial, 10 in the French one), so every atlas is matched by bitmap.
- Format notes: `fcofte.py` (FCO/FTE reader/writer, all 3,402 FCO + 3,395 FTE round-trip byte-identical; FCO run
  ranges are inclusive; list 3 = ruby/furigana), `svrio.py` (index-level SVR edit, CSM1 CLUT order + PS2 swizzle,
  write(read(b)) == b).

## Mapping (src/platform/dc_rpc_pad.c: DC A->Cross, B->Circle, X->Square, Y->Triangle, Start->Start, LT->L1, RT->R1)
A prompt names the PS2 button the game reads, so the DC prompt is the DC control that produces that button. The game
reads buttons only through its four CPadAttach layer tables (SLUS_218.46, 28-byte entries {logical bit, 0, type,
raw masks x4}; re-dumped 2026-12-08, docs/INPUT_TEST.md): 0x007540B0 menus = Cross Circle Start Select(debug) D-pad
Triangle Square L1 R1 L3; 0x007542D0 gameplay = Cross Circle Square Triangle L1 R1; 0x00767810 = Cross Circle L1+R1;
0x00767990 Werehog = Square Circle Triangle Cross R1 L1 D-pad. No table maps L2, R2 or R3, so no prompt can ask
for them; every button a table uses has a stock-pad control in dc_rpc_pad.c.
| PS2 prompt | DC prompt | drawn as |
|---|---|---|
| × Cross | A | red disc, white A |
| ○ Circle | B | blue disc, white B |
| □ Square | X | yellow disc, dark X |
| △ Triangle | Y | green disc, white Y |
| L1 / R1 cap, text "L1"/"R1" | L / R trigger, text "L"/"R" | dark trigger cap with letter; digit code removed |
| START | Start | round Start button + START label |
| D-pad | D-pad | DC cross pad |
| left stick ("L" dome) | analogue stick | thumb cap on gate; tilt kept per animation frame |
| font ○ □ △ × | Ⓑ Ⓧ Ⓨ Ⓐ | white ring + letter in the original glyph's ink box and colour |
Not on a stock DC pad (dc_rpc_pad.c: Z->Select, C->L2, D->R2; no right stick, L3/R3): found occurrences are listed
under Open issues, not edited.

## Pipeline
1. `survey.py` (dev): content survey of every unique SVR (sha1 list from `converted/svr_index.tsv`) and every FTE/FCO;
   incremental caches in `build-buttons/survey/`. `curate.py` (dev) applies the reviewed decisions -> `prompts.csv`.
2. `gen_buttons.py ASSETS` (build stage): for each original sha1 in `prompts.csv` writes
   `converted/buttons/<orig sha1>.svr|.fco` (same size, header, format, dimensions) + `map.csv`.
   SVR: original icon pixels (alpha>0 component touching the icon rect, +3 px) cleared, DC glyph (`dcglyphs.py`,
   original procedural art, 8x supersampled) drawn into rect+1 px; only pixels inside the prompt windows change.
   Indexed textures keep every palette entry used outside the windows; new colours go to freed/unused entries
   (deterministic weighted median cut), the rest map to the nearest kept colour. FCO: digit code deleted, runs shifted.
3. `afs_plugin.py` (`build_dc_afs.py --plugin`, last): leaves whose original sha1 is in `map.csv` are replaced in place
   (same container, name, order) -> the game's own UI code loads them through the original AFS ids, names, texture
   rects and glyph codes. A replaced SVR then goes through the normal build-time texture path (converted/tex/<sha1>.dt
   in DT mode, or a chained PVR-native `.svr` converter, which receives the substituted bytes). Nothing at runtime.
4. `tests/buttons/check_buttons.py`: host checks + contact sheets (`build-buttons/sheets/`).
5. `audit_afs.py` (`make -C tests/buttons audit AFS=...`): coverage audit of a BUILT DC ONEPS2.AFS - what the game
   binds. Every .svr leaf, every .fte atlas and every .fco is read from the AFS and decoded through the PVN1 leaf path
   (tests/pvr/pvn_decode.py: PAL4/PAL8/16-bit/VQ as the PowerVR2 samples it, fixed PSMT4 swizzle), never from the PS2
   originals. Detectors: face discs (symbol hue on a dark disc, disc-shaped component, thin symbol), shape matches
   of the L1/R1/START/D-pad/stick references (tolerant to 16-bit/VQ storage), white outline symbols, font symbol
   glyphs, L/R+digit pairs and words (SELECT, L2/R2/L3/R3, DUALSHOCK, 'left analog stick') read with letter
   references from the labelled vmutext tables. Each hit is tied to its source by the PVN1 svr_id / .fco sha1:
   dc (built from a substitute) / missed (original that map.csv replaces) / gap (no plugin covers it). Reviewed
   false positives: `audit_allow.csv` (texture or table + reason). `--cal`: every known prompt texture of prompts.csv
   must be found in its PVN1 form. `--overlay DIR`: audit the AFS as the build would store it with a candidate
   gen_buttons output. A face/shape/mono hit in a 'gap' leaf that the exact source SVR (svr_id -> inventory) does not
   show is allowed as a stored-form artifact (16-bit / VQ / T4-plan baked colours; listed in the summary); 'dc' leaves
   are never rechecked. Exit 1 on any remaining hit.
6. `tests/pvr/check_btn_pvn.py ASSETS DC.AFS OUT [PVRTEX_OUT]` (`make -C tests/buttons pvn AFS=...`): every substituted
   prompt texture is stored as its 'btn' PVN1 leaf (PAL4 exact / PAL8 with 128 colours, no VQ, never baked), no PS2 original is left,
   and check_buttons.py passes on the decoded leaves.

## Inventory (survey 2026-12-08, 2026-12-22: 9,153 unique SVRs, 3,394 FTE atlases / 2,734 unique, all FCO cells)
Reviewed contact sheets: `build-buttons/probe/crops_*.png`, `build-buttons/survey/glyph_sheet.png`.
| where | PS2 prompts found | DC replacement |
|---|---|---|
| ui_key_00 (11 language/scene variants) | × ○ L1 R1 | A B L R |
| ui_key_01 (6) | START, D-pad, △ | Start, D-pad, Y |
| ui_key_04 (6 dark + 1 white legend) | left stick "L" dome; white "L" stick cap | analogue stick; mono stick cap |
| ui_ml_navi (6), cp_ev_result2_key (6) | ○ D-pad / × ○ D-pad | B D-pad / A B D-pad |
| ui_option_key, ui_key01_ps2, ui_cap_talk_bottun, ctrl_info_icon2 | × ○ / × / × ○ △ □ / × ○ △ □ | A B X Y |
| cp_ev_qte_ps2(=cp_ps2_qte00), cp_qte_ps2icon, bcp_sso_aa01/aa02 | QTE discs × ○ △ □ | A B X Y |
| cp_ps2_qte01, cp_ev_qte_ps2_02 | cracked QTE discs | DC disc + original cracks/ring |
| cp_ps2_qte00 (entry 1864) | white outline × ○ △ □ legend | white circled A B X Y |
| bcp_sso_08 / bcp_sso_10 | left-stick tilt frames | stick, tilt per frame |
| cp_ev_aa01 (Werehog action sheet, 12 stored copies; 2026-12-22) | large R1 cap | R cap |
| cp_so_aa01 (Sonic action sheet, 24 copies) | large L1 cap, large R1 cap | L cap, R cap |
| cp_ev_aa_ps201 / cp_ev_aa_ps202 (Werehog, 12 copies each) | 14 / 2 left-stick tilt frames | stick, tilt per frame (x and y) |
| 61 font atlases (tutorial_ps2, pause_ps2, boss_ps2, evil_result_ps2, Chip_Talk_*, CautionMessage_ps2, SaveMain_ps2, option_pad, stage_select, NPC/Gallery docs ...) | 127 glyphs: □ 42, ○ 37, △ 24, × 24 | circled X B Y A (mono, ink colour kept) |
| 31 FCO tables (JP/EN/FR/DE/IT/ES) | 67 "L1"/"R1" (30 L1, 37 R1) | "L"/"R" |
| ui_option_key02 (4719 EU / 4720 US options key sheet) | PS2 D-pad (found by audit_afs.py 2026-12-08) | DC D-pad |
| 4 English FCO tables (boss_ps2_text stage075, Chip_Talk stg031 / stg111 / stg175) | 7 x "left analog stick" | "analog stick" (WORD rows) |
False positives rejected by review: stage/enemy/effect textures (rocks, plants, barrels, effects), letters/medals, kana
"mu", lower-case o, degree sign, kanji "kai" (glyph rules in survey.py SYM_RULE, measured).
Left unchanged (not PS2 prompts): Wii/GC-style sheets ui_key_02/03, ui_ctrl_focus01/02/03, ui_fs_ctrlicon and the
lettered buttons in ui_option_key; cp_evil_aa04 (Wii remote B); generic arrows/rings of the stick animations.

## Measurements (host, 2026-12-08)
- `gen_buttons.py`: 110 SVR (264 icons/glyphs, 156,637 px, 129,609 bytes changed of 2,800,192; every SVR keeps
  size/header/format) + 31 FCO (67 edits, 1,152,496 -> 1,152,228 bytes). 18.4 s wall, deterministic. Covers 585 SVR
  file copies. Quantisation error (mean premultiplied, 0-255): avg 2.7; worst the 4-bit cp_ev_result2_key copies 26-28
  (16-colour palette: D-pad rendered blue-grey). 2026-12-08: + ui_option_key02 D-pad (4-bit, 325 px, error 6.9) and 7
  WORD edits in 4 FCO -> 111 SVR (265 icons/glyphs) + 32 FCO (74 text edits); all earlier outputs byte-identical.
- `tests/buttons/check_buttons.py`: ALL PASS, 265/265 prompts (cross->A 51, circle->B 69, square->X 49, triangle->Y 37,
  L1->L 11, R1->R 11, START 6, DPAD 19, LSTICK->STICK 12); no pixel outside a prompt window changed; every FCO cell
  equals the original minus exactly the listed codes (L1/R1 digit, WORD codes).
- `tests/buttons/test_afs_plugin.py` (build_dc_afs.rebuild + plugin, svr mode): ALL PASS, 353 AFS entries rebuilt,
  353 touched, 636 leaves substituted, all other leaves and container layouts byte-identical.
- Survey cost: textures ~40 min cold for 9,153 SVRs (memguard 1000 MiB), text ~10 min; reruns use the caches.

## Coverage audit (2026-12-08, DC AFS of b17: 2,008 extents, 6,654 unique .svr, 845 .fte, 844 .fco)
- `--cal`: 265 known prompts in 111 textures, every texture found (8 single icons are found only through a sibling
  icon of the same texture: the 4-bit cp_ev_result2_key cross and the cracked QTE squares; the bcp_sso stick frames
  register as face discs). Worst shape distances START 3.7, DPAD 5.9, L1 7.6, R1 7.8, LSTICK 9.2 (threshold 14).
- Remaining in b17 before this change: the PS2 D-pad of ui_option_key02 (2 entries) and 7 'left analog stick' in 5
  English cells (boss_ps2_text stored at 762/1281/1800/2891/4160/4680, Chip_Talk stg031/111/175). With them (--overlay):
  0 remaining, 201 hits allowed (`audit_allow.csv`: stage/enemy/NPC art, UI rings, medals, pointers, option menu
  letters, the O of 'OK', the main-menu stick gate ring, FURCHTBAR, the unused test NPC table). No Select / L2 / R2 / L3
  / R3 / right-stick prompt anywhere; no font symbol glyph left in any atlas a stored .fte references (605 font pages
  that no stored .fte references are not drawable and not scanned).
- Cost: 6.6-8.6 min cold measured (memguard 3000 MiB; slower with emulators running), ~25 s with the caches
  (content-keyed, build-buttons/audit).
- b19 DC AFS (pvrtex CLASS_VERSION 6 with the T4 bake plan, 17:15 build): 195 hits, 189 allowed by audit_allow.csv
  and 6 stored-form artifacts: cp_sonic_01 (entries 739 / 741 / 742, dark oval with a blue rim; 5 leaves) and
  eu_kk_saku01 (3026, fence lattice). Both are T4 textures the plan bakes; their exact and PAL4 forms give no hit,
  the baked colours cross the face-disc thresholds. Exit 0 with the recheck. check_btn_pvn: PASS, 111/111 prompt
  textures stored exact (PAL4 75, PAL8 34, ARGB4444 2), 0 PS2 originals left. `--cal` unchanged (the 8 single icons
  above decode exactly in their PVN1 form: same detector input as in b17).
- T4 plan and prompts: t4_plan.tsv of b19 lists 24 button-prompt ORIGINALS (stg176 18; stg011/012/021/031/051/175 1
  each). They never reach pvrtex (afs_plugin substitutes first; substitutes are class 'btn', never baked), so the DC art
  is intact, but t4_plan.py's `path_class` never returns 'btn' (its btn exclusion is dead): the plan counts those 24
  as baked while their substitutes keep a CLUT each. Fix belongs to t4_plan.py (class from the buttons map.csv, as
  pvrtex afs_plugin `_classes`); reported to the PVR workstream.

## Any-size caps and sticks (2026-12-22)
- Found in play: night Dragon Road (stage 0x3C) showed a PS2 "R1" cap (cp_ev_aa01). Missed because every cap / stick
  detector was tied to the ui_key icons' size: the survey matched exact pixels at 32x16 / 25x24, the audit components
  within 2 px of that size (these caps are 76x31 / 82x32, the sticks 38x33), the face detector needs a symbol hue, and
  curate.py only looked at listed texture names, so nothing reported them.
- Detectors now (survey.py `caps`, `icons_any`; used by survey, curate and audit): L / R directly left of 1 / 2 / 3 read
  glyph by glyph on a dark plate at any size; stick / START / D-pad by the luminance shape of a component, 14-96 px,
  touching strip frames cut apart. curate.py prints `UNLISTED` for such a hit in a texture no list covers.
- Survey rerun over all 9,153 unique SVRs: the class is these 4 textures (60 stored copies), no `UNLISTED` hit. Wii "B" caps
  of cp_evil_aa04 are another platform's art and stay.
- prompts.csv: +19 rows (4 textures: 1 L1, 2 R1, 16 sticks) -> 115 SVR (284 icons / glyphs) + 32 FCO (74 edits).
  check_buttons.py ALL PASS 284/284. `--cal`: 0 textures missed, 9 single icons found only through a sibling (the 8 above
  + one foreshortened stick frame of cp_ev_aa_ps201).
- Audit of the DC AFS of 2026-12-22 (6,634 unique .svr): before 48 remaining (L1 4, R1 6, stick frames 28, 10 originals of
  map.csv rows), all in the 4 textures; with the new gen_buttons output (`--overlay`) 142 hits, all allowed, 0 remaining.
- Not yet seen in game: needs a build (stamps buttons -> vmutext, t4plan, ramplan, afs, GDI).

## In-game check (2026-12-21, emulator PNGs of b196-b199 story runs + tests/input/game/ui_text.pad)
- Static audit rerun (audit_afs.py on the 2026-12-14 DC AFS, 6,634 unique .svr, 845 .fte, 844 .fco): 142 hits, all
  allowed (21 stored-form artifacts), 0 remaining PS2 prompts.
- DC prompts seen correct: options and SELECT FILE footers (D-pad Select, red A Accept, blue B Back), Chip talk
  advance (red A disc), tutorial text glyph ("You can press the Ⓐ button to jump!", circled A), title menu.
- Text legibility bug, fixed as a class: every build-time substituted UI atlas (vmutext: VMU caution / save messages;
  fskip_menu: options labels) reached the PVR converter as an unknown sha1, so class 'world', stored at 1/8 per side
  (256x256 -> 32x32): the "Now saving... Do not remove the VMU in Controller A ..." box and the options row labels were
  unreadable blur. pvrtex/afs_plugin.py now gives a substitute its original's class (docs/PVR.md); check_btn_pvn.py
  fails on a reduced substitute. A census of every texture a .sncp names: all class 'ui' except 8 of the unused
  test-NPC entry 2862.
- Not yet seen in game: pause items (drawn under TR: ws-vis), QTE, boss, world map, result-screen prompts. Their
  textures and glyphs are covered by the static audit above; movies (SFD) not checked. Mono font symbols are
  11-16 px (legibility on a TV = physical-DC check).

## Open issues
- Language data (fixed, updated 2026-12-10): build_dc_afs now stores the lang-1 English set and aliases base + FR/DE/IT/ES
  ids to it (the base ids hold Japanese data; checked by assets/tools/check_langalias.py).
- Prompt words: "left analog stick" -> "analog stick" (7 occurrences, 5 English cells); START is DC-correct; "L Stick" /
  "Control Stick" cells are other-platform variants the PS2 build never selects. The letter reader covers Latin
  tables only: Japanese text (e.g. a "left stick" wording) is not read; the DC AFS stores English for the aliased
  language ids. No L2/R2/L3/R3/SELECT prompts exist (one "R2" hit is the word FURCHTBAR, allowed).
- 1 unused test NPC table (entry 4609 fte_FileName) names atlases that do not exist: not scanned.
