/* Code overlays (MWo3 PS2ROOT/BIN, MWo3 images): tables generated at build time by tools/overlays.py.
 * The game loads an overlay with its own file I/O into the PS2 data window (ENM_DAY/ENM_NIGH at 0x008CEA00,
 * boss overlays at 0x00983B00); its code exists only as translated SH-4 functions ovl_<NAME>_<addr>. On load
 * dc_overlay_load (replaces func_0053B870) rewrites code pointers (vtables, init tables) to SH-4 addresses. */
#ifndef DC_OVERLAY_H
#define DC_OVERLAY_H
#include <stdint.h>
#define DC_OVL_LO 0x008CEA00u
#define DC_OVL_HI 0x009A6980u
typedef struct { uint32_t ps2; void (*fn)(void); } dc_ovl_fn;
typedef struct { uint32_t at, target, own; } dc_ovl_patch;   /* word at `at` holds PS2 address `target` (own: overlay fn, else main fn) */
typedef struct {
    const char *name; uint32_t id, load, cstart, cend, fend;
    const dc_ovl_fn *fn; unsigned nfn;
    const dc_ovl_patch *own; unsigned nown;     /* words inside the overlay image */
    const dc_ovl_patch *mainp; unsigned nmain;  /* words in the main executable's data (vtables of overlay classes) */
} dc_ovl_desc;
extern const dc_ovl_desc dc_ovl_table[];
extern const unsigned dc_ovl_count;
/* PS2 address in an overlay region -> SH-4 function of the resident overlay, or 0. */
void *dc_overlay_resolve(uint32_t ps2addr);
/* Replacement for the game's overlay loader func_0053B870(path, buf): same contract (returns 1 on success). */
int32_t dc_overlay_load(const char *path, char *buf);
#endif
