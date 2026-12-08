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

## Inventory (survey 2026-12-08: 9,153 unique SVRs, 3,394 FTE atlases / 2,734 unique, all FCO cells)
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
| 61 font atlases (tutorial_ps2, pause_ps2, boss_ps2, evil_result_ps2, Chip_Talk_*, CautionMessage_ps2, SaveMain_ps2, option_pad, stage_select, NPC/Gallery docs ...) | 127 glyphs: □ 42, ○ 37, △ 24, × 24 | circled X B Y A (mono, ink colour kept) |
| 31 FCO tables (JP/EN/FR/DE/IT/ES) | 67 "L1"/"R1" (30 L1, 37 R1) | "L"/"R" |
False positives rejected by review: stage/enemy/effect textures (rocks, plants, barrels, effects), letters/medals, kana
"mu", lower-case o, degree sign, kanji "kai" (glyph rules in survey.py SYM_RULE, measured).
Left unchanged (not PS2 prompts): Wii/GC-style sheets ui_key_02/03, ui_ctrl_focus01/02/03, ui_fs_ctrlicon and the
lettered buttons in ui_option_key; generic arrows/rings of the stick animations.

## Measurements (host, 2026-12-08)
- `gen_buttons.py`: 110 SVR (264 icons/glyphs, 156,637 px, 129,609 bytes changed of 2,800,192; every SVR keeps
  size/header/format) + 31 FCO (67 edits, 1,152,496 -> 1,152,228 bytes). 18.4 s wall, deterministic. Covers 585 SVR
  file copies. Quantisation error (mean premultiplied, 0-255): avg 2.7; worst the 4-bit cp_ev_result2_key copies 26-28
  (16-colour palette: D-pad rendered blue-grey).
- `tests/buttons/check_buttons.py`: ALL PASS, 264/264 prompts (cross->A 51, circle->B 69, square->X 49, triangle->Y 37,
  L1->L 11, R1->R 11, START 6, DPAD 18, LSTICK->STICK 12); no pixel outside a prompt window changed; FCO cells
  differ only by the removed digit.
- `tests/buttons/test_afs_plugin.py` (build_dc_afs.rebuild + plugin, svr mode): ALL PASS, 353 AFS entries rebuilt,
  353 touched, 636 leaves substituted, all other leaves and container layouts byte-identical.
- Survey cost: textures ~40 min cold for 9,153 SVRs (memguard 1000 MiB), text ~10 min; reruns use the caches.

## Open issues
- Not yet verified in the running game (host checks only; no emulator run by this workstream): check the tutorial,
  pause, QTE, boss and option screens once the boot reaches them; mono font symbols are 11-16 px (legibility on a TV = physical-DC check).
- Language data: build_dc_afs aliases the language targets to the BASE ids, but the base ids hold the JAPANESE data
  (e.g. tutorial 2877: 191 glyphs, 68 ruby runs; English 4666: 82 glyphs, 0 ruby). With OSD language 1 the DC build
  currently shows Japanese text. Fix proposed in `assets/tools/buttons/integration.patch` (store the lang-1 English
  set, alias base + FR/DE/IT/ES to it; same 515 stored ids). Prompts are replaced in every language either way.
- Prompt words are not rewritten: "left analog stick" texts stay (DC has one stick); words like START are already
  DC-correct. No L2/R2/L3/R3/SELECT prompts were found (one "R2" hit is the word FURCHTBAR, not edited).
- 1 unused test NPC table (entry 4609 fte_FileName) names atlases that do not exist: not scanned.
