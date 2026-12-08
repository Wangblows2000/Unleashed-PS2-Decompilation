/* PS2RNA stream test: real ADX music through the native IOP side of CRI DTX/SJX/PS2RNA (src/platform/dc_rna.c) on
 * AICA channels 48..63 (src/aica/aica_sd.c, direct SH-4 programming). The EE side is replayed with the same packet
 * formats the CRI libraries use (docs/AUDIO_PS2RNA.md): two remote SJ rings (L/R s16 mono, 16 KiB each), SJX and
 * PS2RNA objects, PCM chunks delivered by sceSifSetDma, SJX packets declaring filled chunks (line 1) and returning
 * the chunks the AICA cursor has passed (line 0), PS2RNA packets for channels/rate/volume/play.
 * The ADX is decoded on the SH-4 with dc_adx_decode_frame (measured: decode cost per second of audio), plus the cost
 * of the DTX/DMA path and of CPU vs G2-DMA uploads to AICA RAM. Serial lines "AICA-RNA:". */
#include <kos.h>
#include <dc/spu.h>
#include <stdio.h>
#include <string.h>
#include "platform/dc_rna.h"
#include "platform/dc_adx.h"
#include "aica/aica_sd.h"

extern const uint8_t adx_menu[], adx_menu_end[];

#define RING   0x4000u
#define CHUNK  0x800u                          /* bytes per SJ chunk (1024 s16 samples) */
#define WORK0  0x00110000u                     /* IOP work addresses of the two remote SJs (ring = work + 0x100) */
#define WORK1  0x00118000u
#define EEWK_LEN 0x880u
static uint8_t sjx_ee[EEWK_LEN] __attribute__((aligned(64))), rna_ee[EEWK_LEN] __attribute__((aligned(64)));
static uint8_t sjx_pk[EEWK_LEN] __attribute__((aligned(64))), rna_pk[EEWK_LEN] __attribute__((aligned(64)));
static int16_t pcm_l[RING / 2] __attribute__((aligned(32))), pcm_r[RING / 2] __attribute__((aligned(32)));
static uint32_t seq_sjx, seq_rna, h_sjx[2], h_obj;
static uint32_t W(const void *p) { return *(const uint32_t *)p; }
static void Wset(void *p, uint32_t v) { *(uint32_t *)p = v; }

static uint32_t rpc(uint32_t fno, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t s[4] = { a0, a1, a2, a3 }, r[4] = { 0 };
    dc_rna_rpc(fno, s, 16, r, 16);
    return r[0];
}
static void dma(const void *src, uint32_t dst, uint32_t n) {
    uint32_t d[4] = { (uint32_t)(uintptr_t)src, dst, n, 0 };
    if (!dc_rna_setdma(d, 1)) printf("AICA-RNA: DMA to %#lx not consumed\n", (unsigned long)dst);
}
/* send one DTX packet (iopwk = id's work) and return the reply count */
static uint32_t packet(uint8_t *pk, uint8_t *ee, uint32_t iopwk, uint32_t *seq, uint32_t n) {
    uint32_t dl = EEWK_LEN - 0x40;
    Wset(pk, n);
    Wset(pk + dl + 0x3C, *seq);
    dma(pk, iopwk, EEWK_LEN);
    if (W(ee + dl + 0x3C) != *seq + 1) printf("AICA-RNA: DTX reply seq %lu, expected %lu\n", (unsigned long)W(ee + dl + 0x3C), (unsigned long)(*seq + 1));
    *seq += 2;
    return W(ee);
}

/* ADX source */
static dc_adx_info in;
static int32_t hist[2][2];
static uint32_t pos;                           /* samples decoded */
static uint64_t dec_us;
static void decode(int16_t *l, int16_t *r, uint32_t n) {   /* n multiple of 32 */
    int16_t fr[64];
    uint64_t t0 = timer_us_gettime64();
    for (uint32_t i = 0; i < n; i += 32) {
        uint32_t off = in.data_start + (pos / 32) * 18 * in.channels;
        if (off + 18 * in.channels > (uint32_t)(adx_menu_end - adx_menu)) { pos = 0; off = in.data_start; hist[0][0] = hist[0][1] = hist[1][0] = hist[1][1] = 0; }
        dc_adx_decode_frame(&in, adx_menu + off, fr, hist);
        for (int k = 0; k < 32; k++) { l[i + k] = fr[2 * k]; r[i + k] = fr[2 * k + 1]; }
        pos += 32;
    }
    dec_us += timer_us_gettime64() - t0;
}

/* ring state as the EE sees it */
static uint32_t wr_off;                        /* next ring offset the EE writes (same for L and R) */
static int held;                               /* chunks outstanding at the IOP */
static uint32_t sjx_n;
static void fill_chunk(void) {
    decode(pcm_l, pcm_r, CHUNK / 2);
    dma(pcm_l, WORK0 + 0x100 + wr_off, CHUNK);
    dma(pcm_r, WORK1 + 0x100 + wr_off, CHUNK);
    for (int c = 0; c < 2; c++) {              /* SJX entry: line 1 (filled), handle, ring address, length */
        uint8_t *e = sjx_pk + 0x10 + sjx_n++ * 16;
        memset(e, 0, 16); e[1] = 1;
        Wset(e + 4, h_sjx[c]); Wset(e + 8, (c ? WORK1 : WORK0) + 0x100 + wr_off); Wset(e + 12, CHUNK);
    }
    wr_off = (wr_off + CHUNK) & (RING - 1);
    held++;
}
static void rna_cmd(uint32_t *n, uint16_t cmd, uint32_t v, uint32_t v2) {
    uint8_t *e = rna_pk + 0x10 + (*n)++ * 16;
    memset(e, 0, 16); e[0] = (uint8_t)cmd; e[1] = (uint8_t)(cmd >> 8);
    Wset(e + 4, h_obj); Wset(e + 8, v); Wset(e + 12, v2);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    if (dc_adx_parse(adx_menu, 4096, &in)) { printf("AICA-RNA: ADX parse failed\n"); return 1; }
    printf("AICA-RNA: ADX ch %lu rate %lu samples %lu loop %lu\n", (unsigned long)in.channels, (unsigned long)in.rate,
           (unsigned long)in.samples, (unsigned long)in.loop_on);

    /* 1. upload cost: CPU (spu_memload) vs G2 DMA (spu_dma_transfer), 64 KiB of PCM, AICA scratch buffer */
    {
        static int16_t buf[32768] __attribute__((aligned(32)));
        decode(buf, buf + 16384, 16384);
        uint32_t a = snd_mem_malloc(65536);
        uint64_t t0 = timer_us_gettime64();
        for (int i = 0; i < 4; i++) spu_memload(a, buf, 65536);
        uint64_t t1 = timer_us_gettime64();
        for (int i = 0; i < 4; i++) spu_dma_transfer(buf, a, 65536, 1, NULL, NULL);
        uint64_t t2 = timer_us_gettime64();
        printf("AICA-RNA: upload 256 KiB: cpu %llu us, g2dma %llu us (blocking)\n", (unsigned long long)(t1 - t0), (unsigned long long)(t2 - t1));
        snd_mem_free(a);
        pos = 0; dec_us = 0; memset(hist, 0, sizeof hist);
    }

    /* 2. DTX servers and objects (as CRI's DTX_Create / SJUNI_CreateRmt / SJX_Create / PS2RNA_Create) */
    uint32_t dtx_sjx = rpc(2, 0, (uint32_t)(uintptr_t)sjx_ee, 0x00120000u, EEWK_LEN);
    uint32_t dtx_rna = rpc(2, 1, (uint32_t)(uintptr_t)rna_ee, 0x00121000u, EEWK_LEN);
    uint32_t rm0 = rpc(0x422, 0, WORK0, 0x100 + RING, 0), rm1 = rpc(0x422, 0, WORK1, 0x100 + RING, 0);
    h_sjx[0] = rpc(0x400, 0x0C000000u, rm0, 1, 0x0C100000u);
    h_sjx[1] = rpc(0x400, 0x0C000040u, rm1, 1, 0x0C100040u);
    h_obj = rpc(0x408, 2, 0, rm0, rm1);
    printf("AICA-RNA: dtx %lu/%lu rmt %lu/%lu sjx %lu/%lu obj %lu\n", (unsigned long)dtx_sjx, (unsigned long)dtx_rna, (unsigned long)rm0,
           (unsigned long)rm1, (unsigned long)h_sjx[0], (unsigned long)h_sjx[1], (unsigned long)h_obj);

    /* 3. prefill the rings, then play: nch 2, sfreq, volume, pan L/R, play */
    while (held < (int)(RING / CHUNK)) fill_chunk();
    packet(sjx_pk, sjx_ee, 0x00120000u, &seq_sjx, sjx_n); sjx_n = 0;
    uint32_t n = 0;
    rna_cmd(&n, 3, 2, 0); rna_cmd(&n, 4, in.rate, 0); rna_cmd(&n, 5, 0, 256);
    rna_cmd(&n, 9, 0, (uint32_t)-15); rna_cmd(&n, 9, 1, 15); rna_cmd(&n, 2, 1, 0);
    packet(rna_pk, rna_ee, 0x00121000u, &seq_rna, n);
    uint64_t start = timer_us_gettime64();
    printf("AICA-RNA: play t=%llu ms\n", (unsigned long long)(start / 1000));

    /* 4. EE loop at 60 Hz: SJX packet (declare new chunks, receive freed ones), refill freed chunks */
    uint64_t rna_us = 0; uint32_t freed = 0;
    for (int f = 0; f < 60 * 12; f++) {
        uint64_t t0 = timer_us_gettime64();
        uint32_t rc = packet(sjx_pk, sjx_ee, 0x00120000u, &seq_sjx, sjx_n); sjx_n = 0;
        rna_us += timer_us_gettime64() - t0;
        uint32_t back = 0;
        for (uint32_t i = 0; i < rc; i++) if (W(sjx_ee + 0x10 + i * 16 + 4) == 0x0C100000u) back++;   /* L ring returns */
        freed += back; held -= (int)back;
        while (held < (int)(RING / CHUNK)) fill_chunk();
        thd_sleep(16);
    }
    uint64_t wall = timer_us_gettime64() - start;
    n = 0; rna_cmd(&n, 2, 0, 0);
    packet(rna_pk, rna_ee, 0x00121000u, &seq_rna, n);
    dc_rna_stats();
    double audio_s = (double)pos / in.rate;
    printf("AICA-RNA: wall_us=%llu samples=%lu (%.2f s) chunks_returned=%lu decode_us=%llu (%.2f %% of wall) dtx_us=%llu (%.2f %%) g2w=%lu\n",
           (unsigned long long)wall, (unsigned long)pos, audio_s, (unsigned long)freed, (unsigned long long)dec_us,
           100.0 * (double)dec_us / (double)wall, (unsigned long long)rna_us, 100.0 * (double)rna_us / (double)wall,
           (unsigned long)aica_sd_stats.aica_writes);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
