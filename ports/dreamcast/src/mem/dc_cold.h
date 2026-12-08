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
#define DC_COLD_FRAMES 16u                               /* 64 KiB frames passed to dc_cold_init by main.c */
#endif
int dc_cold_prealloc(unsigned nframes);                  /* frame pool before dc_psmem sizes the heap (0 ok / no .cold) */
int dc_cold_contains(uint32_t addr);                     /* addr inside the linked .cold range */
void dc_cold_stats(void);                                /* print page-in / eviction counters */

#ifdef __cplusplus
}
#endif
#endif
