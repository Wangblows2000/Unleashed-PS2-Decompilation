/* dc_cold: cold translated code kept on disc and demand-paged into a 64 KiB frame pool (docs/MEMORY_FIT.md).
 *
 * Build: tests/mem/coldsplit.py writes a linker script (KOS shlelf.xc + a .cold output section at VMA
 * DC_COLD_VMA) that places every game object NOT in the measured hot set into .cold. The ELF is split with
 *   sh-elf-objcopy -O binary -j .cold   game.elf COLD.BIN      (on the disc data track)
 *   sh-elf-objcopy -O binary -R .cold -R .stack game.elf 1ST_READ.BIN
 * Runtime: dc_cold_init() before the first call into game code (before the sinit table runs). Calls into .cold
 * miss the TLB; the faulting thread reads the 64 KiB page from COLD.BIN through the dc_disc request queue (front
 * of the queue) and the call is retried with the full register context restored (dc_vmem THREAD fill).
 * Without a .cold section (normal build) dc_cold_init() is a no-op returning 0. */
#ifndef DC_COLD_H
#define DC_COLD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define DC_COLD_VMA 0x40000000u

int dc_cold_init(const char *path, unsigned nframes);   /* 0 ok / no cold section; -1 error (printed) */
#ifndef DC_COLD_FRAMES
#define DC_COLD_FRAMES 25u                               /* 64 KiB frames passed to dc_cold_init by main.c (i12: 16 -> 32,
                                                          the gameplay cluster pinned + the rest; carve pays the 1 MiB;
                                                          i18: 29, 3 frames to the ANON pool: dc_cold_prealloc runs before
                                                          psmem sizes ANON, so its pool grows by 192 KiB; g84 steady DR
                                                          ANON ran 2-3 frames short, zram ping-pong ~60 ms/s, while code
                                                          paging was down to ~38 L2 copies/s at night in g88);
                                                          25: +256 KiB ANON; with 29 a 600 KiB capture
                                                          buffer empties 10 zvram zframes early in play, with 25 it takes
                                                          code slots; ANON codec per play 0x3C 132-243 vs 503-742 ms, 0x4E
                                                          median 1.5 vs 3.1 s, 0x54 the same (MEMORY_FIT.md 20.7) */
#endif
int dc_cold_prealloc(unsigned nframes);                  /* frame pool before dc_psmem sizes the heap (0 ok / no .cold) */
int dc_cold_contains(uint32_t addr);                     /* addr inside the linked .cold range */
void dc_cold_stats(void);                                /* print page-in / eviction counters */
int dc_cold_frame_get(void *frame, uint32_t key, uint32_t foff);       /* another PAGED region's page `key` (>= .cold pages, < 512) into a
                                                          pool frame: 0 = copied from the VRAM L2, -1 = read it (dc_cold.c) */
void dc_cold_packed_bad(uint32_t key);                  /* the packed copy of that page goes: it did not decode or its sum is wrong */
void dc_cold_frame_put(void *frame, uint32_t key);      /* ... read and verified: filed in L2 when the frame is taken */
int dc_cold_playing(void);                               /* 1 in the stage's play state only */
int dc_cold_in_play(void);                               /* 1 from the stage's play state to the next load (play_watch) */
/* 64 KiB pages of disc files (AFS entry sector sa, offset eo in the entry) in the same VRAM slots: dc_vmem.c files a page
 * it drops (put) and asks here (get, 0 = copied) before it re-reads the disc. Bytes are the file's: never stale. */
int dc_cold_file_get(uint32_t sa, uint32_t eo, void *dst, int game);
void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *src);
int dc_cold_file_ahead(uint32_t sa, uint32_t eo, const void *src);
/* VRAM L2 (docs/MEMORY_FIT.md section 18): spare texture RAM holds evicted code pages. Called by the thread that owns
 * pvr_mem_* (the texture backend): grow once per flip with the free VRAM (returns the slots added; the caller's free
 * VRAM estimate drops by 64 KiB each), release before a texture is evicted or an allocation fails (returns bytes
 * freed). No-ops without .cold. */
unsigned dc_cold_l2_grow(uint32_t vram_free);
int dc_cold_l2_take(uint32_t a);   /* another tenant's 64 KiB VRAM block becomes a victim slot; 0 = no entry free */
uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi);   /* a victim slot's VRAM block in [lo, hi) for the compressed store */
uint32_t dc_cold_l2_release(uint32_t bytes);        /* any slot (the movie player) */
uint32_t dc_cold_l2_release_idle(uint32_t bytes);   /* only slots holding nothing unique: empty, or a page a frame also holds (before textures) */
uint32_t dc_cold_l2_release_keep(uint32_t bytes);   /* any slot, unused-for-64-flips pages first */
int dc_cold_l2_release_span(uint32_t bytes, int code);   /* one contiguous run of slots covering bytes, the least recently used
                                                      * (code 0: none holding a unique page); 1 = freed, 0 = nothing changed */
/* idle / keep / span (texture pressure) always leave 8 victim slots; after one the slot count does not grow for 1..2 s, and
 * it only ever grows into VRAM that nothing else needed in that time (dc_cold.c l2_window) */

#ifdef __cplusplus
}
#endif
#endif
