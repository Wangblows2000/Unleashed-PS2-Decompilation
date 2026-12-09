/* Code overlays (MWo3 PS2ROOT/BIN/<NAME>.BIN): per-overlay SH-4 images built ahead of time by tools/overlays.py.
 * The game loads an overlay with its own file I/O into the PS2 data window (ENM_DAY/ENM_NIGH at 0x008CEA00, the nine
 * boss overlays at 0x00983B00; one resident per region): header + MIPS text + data. Its code exists only as the SH-4
 * image BIN/<NAME>.SH4, read into the KOS heap, relocated and attached by dc_overlay_load (= the game's loader
 * func_0053B870, src/game/sdk_map.txt). Attaching rewrites code pointers to SH-4 addresses (the overlay's own data:
 * vtables, init table; main data: vtables of overlay classes). Main code that names an overlay function reaches it
 * through a gamelink thunk -> dc_ovl_tramp -> dc_overlay_resolve; computed calls through mips_resolve. */
#ifndef DC_OVERLAY_H
#define DC_OVERLAY_H
#include <stdint.h>
#define DC_OVL_LO 0x008CEA00u
#define DC_OVL_HI 0x009A6980u
typedef struct { uint32_t ps2; void (*fn)(void); } dc_ovl_fn;
typedef struct { uint32_t at, target, own; } dc_ovl_patch;   /* word at `at` holds PS2 address `target` (own: overlay fn, else main fn) */
typedef struct {
    const char *name; uint32_t id, load, cstart, cend, fend;
    const dc_ovl_fn *fn; unsigned nfn;          /* sorted by ps2 */
    const dc_ovl_patch *own; unsigned nown;     /* words inside the overlay's PS2 image */
    const dc_ovl_patch *mainp; unsigned nmain;  /* words in the main executable's data (vtables of overlay classes) */
} dc_ovl_desc;                                  /* first in every SH-4 image (tools/overlays.py write_tab) */
/* 'DCO1' image file header (2048 bytes on disc; blob follows, then nreloc u32 blob offsets to add the load address to) */
typedef struct { uint32_t magic, id, load, blob, bss, nreloc, reloc_off, sum32; char name[16]; } dc_ovl_hdr;
#define DC_OVL_MAGIC 0x314F4344u
#define DC_OVL_HDR 2048u
/* PS2 address in an overlay region -> SH-4 function of the resident overlay, or 0. */
void *dc_overlay_resolve(uint32_t ps2addr);
/* 1 when addr lies in a resident overlay's SH-4 image (a patched code pointer). */
int dc_overlay_contains(uint32_t addr);
/* Replacement for the game's overlay loader func_0053B870(path, buf): same contract (returns 1 on success). */
int32_t dc_overlay_load(const char *path, char *buf);
/* gamelink thunk target: the resident function for ps2addr; reports and halts when no resident overlay defines it. */
void *dc_ovl_thunk_target(uint32_t ps2addr);
/* image trap stub target (main function the overlay calls that the main link does not hold): reports and halts. */
void dc_ovl_missing(const char *name);
#endif
