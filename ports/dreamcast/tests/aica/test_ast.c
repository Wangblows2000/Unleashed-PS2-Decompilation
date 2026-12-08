/* AST stream test: a build-time converted ADX (MENU.ADX -> AST1 by src/aica/tools/adx2aica.c, test loop 96000..288000)
 * played natively by the AICA (aica_ast.c): no SH-4 decode, ring refills by G2 DMA (src/dma) or CPU copy.
 * Serial "AICA-AST:" lines; build-aica/run_ast/audio.wav is compared with the original PCM by analyze_ast.py. */
#include <kos.h>
#include <dc/g2bus.h>
#include <dc/spu.h>
#include <dc/sound/sound.h>
#include <stdio.h>
#include <string.h>
#include "aica/aica_ast.h"
#include "aica/aica_sd.h"
#include "platform/dc_adx.h"

typedef uint32_t dc_dma_ticket;
extern dc_dma_ticket dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, void (*cb)(void *), void *arg);
extern void dc_dma_wait(int engine, dc_dma_ticket t);

/* "before": the replaced runtime path decodes ADX on the SH-4 (dc_adx.c) and moves 16-bit PCM (4x the bytes of
 * AICA ADPCM) into sound RAM. Measured on the first 256 KiB of MENU.ADX (stereo 48 kHz). */
extern const uint8_t adx_head[], adx_head_end[];
static int16_t pcm[32 * 2 * 64] __attribute__((aligned(32)));
static void bench_before(void) {
    dc_adx_info in;
    if (dc_adx_parse(adx_head, 2048, &in)) { printf("AICA-AST: before: ADX parse failed\n"); return; }
    uint32_t fb = 18 * in.channels, nfr = (uint32_t)(adx_head_end - adx_head - in.data_start) / fb;
    int32_t hist[2][2] = { { 0, 0 }, { 0, 0 } };
    uint64_t t0 = timer_us_gettime64(), cpy = 0, dmat = 0;
    uint32_t aram = snd_mem_malloc(sizeof pcm);
    for (uint32_t f = 0; f < nfr; f++) {
        dc_adx_decode_frame(&in, adx_head + in.data_start + f * fb, pcm + (f % 64) * 32 * in.channels, hist);
        if (f % 64 == 63) {                        /* 64 frames of PCM -> sound RAM: CPU copy, and G2 DMA */
            uint64_t a = timer_us_gettime64();
            spu_memload(aram, pcm, sizeof pcm);
            uint64_t b = timer_us_gettime64();
            dc_dma_wait(1, dc_dma_aica(aram, pcm, sizeof pcm, 0, NULL, NULL));
            cpy += b - a; dmat += timer_us_gettime64() - b;
        }
    }
    uint64_t us = timer_us_gettime64() - t0 - cpy - dmat;
    double sec = (double)nfr * 32 / in.rate;
    printf("AICA-AST: before: ADX decode %lu frames (%lu ch, %.2f s of audio) in %llu us = %.2f %% SH-4; PCM copy CPU %.2f %% / G2 DMA submit+wait %.2f %% (%lu B/s)\n",
           (unsigned long)nfr, (unsigned long)in.channels, sec, (unsigned long long)us, us / sec / 1e4, cpy / sec / 1e4, dmat / sec / 1e4,
           (unsigned long)(in.rate * 2 * in.channels));
    snd_mem_free(aram);
}

extern const uint8_t ast_menu[], ast_menu_end[];
static int mem_read(void *ctx, uint32_t off, void *dst, uint32_t n) {
    (void)ctx;
    uint32_t len = (uint32_t)(ast_menu_end - ast_menu);
    if (off >= len) return 0;
    if (n > len - off) n = len - off;
    memcpy(dst, ast_menu + off, n);
    return (int)n;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    aica_sd_init();
    bench_before();
    aica_ast_t *p = aica_ast_open(mem_read, NULL);
    if (!p) { printf("AICA-AST: open failed\n"); return 1; }
    uint64_t t0 = timer_us_gettime64();
    aica_ast_start(p, 256);
    for (int c = 0; c < 2; c++) {
        uint32_t r = aica_ast_ring(p, c);
        if (!r) continue;
        printf("AICA-AST: ring%d %#lx:", c, (unsigned long)r);
        for (int i = 0; i < 16; i++) printf(" %02x", (unsigned)(g2_read_32(SPU_RAM_UNCACHED_BASE + r + (i & ~3)) >> ((i & 3) * 8)) & 0xFF);
        printf("\n");
    }
    printf("AICA-AST: start t=%llu ms prefill_us=%llu\n", (unsigned long long)(t0 / 1000), (unsigned long long)(timer_us_gettime64() - t0));
    uint64_t poll_us = 0; uint32_t loops0 = 0;
    for (int f = 0; f < 60 * 14; f++) {
        uint64_t a = timer_us_gettime64();
        aica_ast_poll(p);
        poll_us += timer_us_gettime64() - a;
        if (aica_ast_stats.loops != loops0) {
            loops0 = aica_ast_stats.loops;
            printf("AICA-AST: loop %lu entered (refill) at t=%llu ms played=%llu\n", (unsigned long)loops0,
                   (unsigned long long)(timer_us_gettime64() / 1000), (unsigned long long)aica_ast_played(p));
        }
        if (f % 120 == 119) {
            uint64_t now = timer_us_gettime64();
            printf("AICA-AST: t=%llu ms played=%llu sh4_expected=%llu\n", (unsigned long long)((now - t0) / 1000),
                   (unsigned long long)aica_ast_played(p), (unsigned long long)((now - t0) * 48000 / 1000000));
        }
        thd_sleep(16);
    }
    uint64_t wall = timer_us_gettime64() - t0;
    printf("AICA-AST: wall_us=%llu played=%llu refills=%lu bytes=%lu dma=%lu refill_us=%lu poll_us=%llu sh4_pct_x100=%llu pitch_sw=%lu err=%ld..%ld expected=%llu\n",
           (unsigned long long)wall, (unsigned long long)aica_ast_played(p), (unsigned long)aica_ast_stats.refills,
           (unsigned long)aica_ast_stats.bytes, (unsigned long)aica_ast_stats.dma, (unsigned long)aica_ast_stats.refill_us,
           (unsigned long long)poll_us, (unsigned long long)(poll_us * 10000 / wall), (unsigned long)aica_ast_stats.pitch_sw,
           (long)aica_ast_stats.err_min, (long)aica_ast_stats.err_max, (unsigned long long)((timer_us_gettime64() - t0) * 48000 / 1000000));
    aica_ast_close(p);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
