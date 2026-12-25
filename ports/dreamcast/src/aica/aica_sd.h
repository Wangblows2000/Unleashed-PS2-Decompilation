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
uint32_t aica_sd_sounding(uint32_t entry);   /* ENVX for a caller that only asks whether it is 0 */
uint32_t aica_sd_left(uint32_t v);           /* us for which voice v (0..47) sounds on for certain; 0: not known, ~0: until its key off */
void aica_sd_set_switch(uint32_t entry, uint32_t value);
uint32_t aica_sd_get_switch(uint32_t entry);
void aica_sd_set_addr(uint32_t entry, uint32_t value);
int  aica_sd_voice_trans(int ch, uint32_t mode, const void *iop, uint32_t spu, uint32_t size);
uint32_t aica_sd_map(uint32_t spu);         /* AICA RAM address of a block-aligned SPU2 address (tests) */
/* PS2RNA PCM stream channels (AICA channels 48..63) */
int  aica_stream_alloc(void);               /* -1 if none */
void aica_stream_free(int ch);
void aica_stream_start(int ch, uint32_t aica_addr, uint32_t nsamples, uint32_t rate, uint32_t vol256, int pan15, int mono);
void aica_stream_go(uint64_t mask);         /* one KYONEX for channels started with aica_stream_start */
void aica_stream_update(int ch, uint32_t rate, uint32_t vol256, int pan15, int mono);
void aica_stream_stop(int ch);
uint32_t aica_chan_pos(int ch);             /* current sample position (CA) */
uint32_t aica_chan_pos_settled(int ch);     /* same after a full AICA sample period of monitor settle (slow path) */
/* statistics */
typedef struct { uint32_t keyon, keyoff, envx_reads, trans_bytes, trans_us, waves, long_waves, aica_writes, preconv, miss_blocks, dma_bytes, sq_bytes, pos_rereads, envx_confirms; } aica_sd_stats_t;
/* CPU -> sound RAM copy (G2 DMA / store queues / CPU by size and alignment; synchronous). aram, src, n multiples of 4. */
void aica_xfer(uint32_t aram, const void *src, uint32_t n);
extern aica_sd_stats_t aica_sd_stats;
extern int aica_sd_trace;
extern uint32_t aica_sd_sim_mon_lag;        /* test hook: model a monitor that lags an MSLC change (aica_sd.c) */
#endif
