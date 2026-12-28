/* Code overlays (MWo3 PS2ROOT/BIN/<NAME>.BIN): per-overlay SH-4 images built ahead of time by tools/overlays.py.
 * The game loads an overlay with its own file I/O into the PS2 data window (ENM_DAY/ENM_NIGH at 0x008CEA00, the nine
 * boss overlays at 0x00983B00; one resident per region): header + MIPS text + data. Its code exists only as the SH-4
 * image BIN/<NAME>.SH4, linked at the overlay's own fixed virtual window inside [DC_OVL_VA, DC_OVL_VA + DC_OVL_VSIZE)
 * and demand-paged from the disc through dc_vmem (one PAGED region for all windows, frames shared with .cold): nothing
 * of the code is read at load, nothing is relocated at run time. dc_overlay_load (= the game's loader func_0053B870,
 * src/game/sdk_map.txt) attaches it: the function table (PS2 -> SH-4) is read into a small resident carve, and the code
 * pointers in the overlay's own data and in main data (vtables of overlay classes) are set to their build-time SH-4
 * values. Main code that names an overlay function reaches it through a gamelink thunk -> dc_ovl_tramp ->
 * dc_overlay_resolve; computed calls through mips_resolve. The never-executed MIPS text the game read is given back to
 * the ANON pool (whole pages) after attach. */
#ifndef DC_OVERLAY_H
#define DC_OVERLAY_H
#include <stdint.h>
#include "dc_disc.h"
#define DC_OVL_LO 0x008CEA00u
#define DC_OVL_HI 0x009A6980u
#define DC_OVL_VA    0x60000000u   /* paged windows of the SH-4 images (tools/overlays.py WIN) */
#define DC_OVL_VSIZE 0x01000000u
#define DC_OVL_MAXPG 32u           /* 64 KiB pages per window (2 MiB) */
#define DC_OVL_L2KEY 256u          /* VRAM L2 key of window page k: 256 + k (src/mem/dc_cold.c; .cold < 256 pages) */
/* resident tables: one 64 KiB block (ANON carve) = function table of region 0 | of region 1 | stream buffer */
#define DC_OVL_TAB      0x10000u
#define DC_OVL_TAB1     0xC000u    /* region 1 (boss) table offset = region 0 (ENM) table capacity */
#define DC_OVL_TABBUF   0xF000u    /* patch-table stream buffer (4 KiB) */
typedef struct { uint32_t ps2, sh4; } dc_ovl_fn;            /* sorted by ps2 */
typedef struct { uint32_t at, val; } dc_ovl_own;            /* word in the overlay's PS2 data: val at attach (0 = none) */
typedef struct { uint32_t at, val, ps2; } dc_ovl_main;      /* word in main data: val at attach, ps2 back at detach */
/* 'DCO4' image file header (sector 0). Sectors 1..: the tables (fn, own, main), then at code_off (whole sectors) the code
 * (linked at va; its 64 KiB pages one behind the other, each packed on its own as in COLD.BIN: src/mem/dc_lzp.h). pk[k] = page k's bytes there,
 * | DC_LZP_RAW when it is stored plain. sum[k]: page k's code words, s = (rotl(s, 5) ^ word) * 0x9E3779B1 (checked
 * at every page-in; one damaged match offset of a packed page changes many words, and their errors cancel out in a sum). main_sig /
 * main_nfn: &dc_ovl_missing and game_funcs_count of the main ELF the image is linked against. hot: bytes of the hot
 * block at the window start (the PROF-sampled functions and their callees, tools/overlays.py; 0 = none). */
typedef struct {
    uint32_t magic, id, load, va, code, npages, cstart, cend, fend;
    uint32_t nfn, fn_off, nown, own_off, nmain, main_off, unres, main_sig, main_nfn, hot, code_off;
    char name[16];
    uint32_t sum[DC_OVL_MAXPG], pk[DC_OVL_MAXPG];
} dc_ovl_hdr;
#define DC_OVL_MAGIC 0x344F4344u
/* PS2 address in an overlay region -> SH-4 function of the resident overlay, or 0. */
void *dc_overlay_resolve(uint32_t ps2addr);
/* 1 when addr lies in a resident overlay's SH-4 code (a patched code pointer). */
int dc_overlay_contains(uint32_t addr);
/* Replacement for the game's overlay loader func_0053B870(path, buf): same contract (returns 1 on success). */
int32_t dc_overlay_load(const char *path, char *buf);
/* gamelink thunk target: the resident function for ps2addr; reports and halts when no resident overlay defines it. */
void *dc_ovl_thunk_target(uint32_t ps2addr);
/* Page addresses (64 KiB) of the hot blocks of the resident overlays, up to max: src/mem/dc_cold.c pins them with the
 * gameplay core at play start (an overlay's hot page is refilled at every eviction otherwise: ovl_fill at night). */
unsigned dc_overlay_hot_pages(uint32_t *va, unsigned max);
/* For the sweep of missing code pages (dc_cold.c next_keep): the pages of the resident enemy overlay (their number, *key = L2 key of the first;
 * 0 = none), the read of one into a frame, and whether it arrived whole (0 also when the overlay was replaced meanwhile). */
unsigned dc_overlay_pages(uint32_t *key);
int dc_overlay_page_submit(uint32_t key, void *dst, dc_disc_req *q);
int dc_overlay_page_ok(uint32_t key, void *dst);
/* Packed pages kept in VRAM (dc_coldpk.h): the sectors of a page of a resident overlay (0 = stored plain, or not resident), and the decode of
 * those sectors, put back at the frame's end: 0 = the page is there and its sum is right. */
uint32_t dc_overlay_packed(uint32_t key);
int dc_overlay_unpack(uint32_t key, void *dst);
/* image trap stub target (main function the overlay calls that the main link does not hold): reports and halts. */
void dc_ovl_missing(const char *name);
#endif
