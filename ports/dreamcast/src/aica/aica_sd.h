/* SCE libsd (SPU2) on the Dreamcast AICA, programmed directly from the SH-4 (the ARM7 runs KOS's idle loop).
 * Used by the AOT-translated SNDFI.IRX driver (IMP_libsd_*), by the libsd remote server (sdr RPC 0x80000701) and
 * by the PS2RNA stream server (dc_rna.c). See docs/AICA.md for the register mapping and its documented limits. */
#ifndef AICA_SD_H
#define AICA_SD_H
#include <stdint.h>
void aica_sd_init(void);                    /* idempotent: AICA RAM allocator, channel reset */
/* libsd entry points (same contracts as sceSd*). */
int  aica_sd_set_param(uint32_t entry, uint32_t value);
uint32_t aica_sd_get_param(uint32_t entry);
void aica_sd_set_switch(uint32_t entry, uint32_t value);
uint32_t aica_sd_get_switch(uint32_t entry);
void aica_sd_set_addr(uint32_t entry, uint32_t value);
int  aica_sd_voice_trans(int ch, uint32_t mode, const void *iop, uint32_t spu, uint32_t size);
uint32_t aica_sd_map(uint32_t spu);         /* AICA RAM address of a block-aligned SPU2 address (tests) */
/* Sound RAM the SE banks do not use (the SPU2 mirror above the highest VoiceTrans), lent out highest first:
 * offset of `bytes` (rounded up to 32) at `align` (power of two, >= 32), 0 if none. Needs the owner's reclaim hook
 * dc_cold_l3_release_range(off, len) (weak; thread context): it must have freed every lent block overlapping
 * [off, off + len), after its DMA, before it returns; a VoiceTrans calls it before writing there. */
uint32_t dc_aica_ram_alloc(uint32_t bytes, uint32_t align);
void dc_aica_ram_free(uint32_t off);
/* PS2RNA PCM stream channels (AICA channels 48..63) */
int  aica_stream_alloc(void);               /* -1 if none */
void aica_stream_free(int ch);
void aica_stream_start(int ch, uint32_t aica_addr, uint32_t nsamples, uint32_t rate, uint32_t vol256, int pan15, int mono);
void aica_stream_go(uint64_t mask);         /* one KYONEX for channels started with aica_stream_start */
void aica_stream_update(int ch, uint32_t rate, uint32_t vol256, int pan15, int mono);
void aica_stream_stop(int ch);
uint32_t aica_chan_pos(int ch);             /* current sample position (CA) */
/* statistics */
typedef struct { uint32_t keyon, keyoff, envx_reads, trans_bytes, trans_us, waves, long_waves, aica_writes, preconv, miss_blocks, dma_bytes, sq_bytes, reclaims; } aica_sd_stats_t;
/* CPU -> sound RAM copy (G2 DMA / store queues / CPU by size and alignment; synchronous). aram, src, n multiples of 4. */
void aica_xfer(uint32_t aram, const void *src, uint32_t n);
extern aica_sd_stats_t aica_sd_stats;
extern int aica_sd_trace;
#endif
