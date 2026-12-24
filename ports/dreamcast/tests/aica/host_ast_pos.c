/* Stream player (src/aica/aica_ast.c) against a simulated AICA cursor: how often the position is read, and that the guard, the
 * refill, the end of a stream and the rate lock still act in time. The cursor runs at the programmed pitch, the drive stalls
 * now and then, polls come every 20 ms or late. Run by host_ast_pos.sh; prints one line per case, exit 1 on a fault. */
#include <kos.h>
#include <math.h>
typedef int irq_mask_t;
static uint64_t T; uint64_t timer_us_gettime64(void) { return T; }
static double cur[64], cps[64]; static uint32_t regs[64][64]; static int on[64], muted[64]; static uint32_t nread, nsettled;
static double hz_of(uint32_t p) { int o = (int)(p >> 11 & 15); if (o > 7) o -= 16; return 44100.0 * (1024 + (p & 1023)) / 1024 * pow(2, o); }
static void g2_write_32(uint32_t a, uint32_t v) {
    const uint32_t c = (a - 0xA0700000u) / 0x80, r = (a & 0x7F) / 4; regs[c][r] = v;
    if (r == 6) cps[c] = hz_of(v); if (r == 10) muted[c] = v >> 8 == 255;
    if (!r) { if (v & 0x4000) { if (!on[c]) cur[c] = 0; on[c] = 1; } else on[c] = 0; }
}
#define g2_read_32(a) 0u
uint32_t aica_chan_pos(int c) { nread++; return (uint32_t)cur[c]; }
uint32_t aica_chan_pos_settled(int c) { nsettled++; return (uint32_t)cur[c]; }
struct { uint32_t pos_rereads, envx_confirms; } aica_sd_stats;
void aica_sd_init(void) {} static int nch; int aica_stream_alloc(void) { return 48 + nch++ % 16; } void aica_stream_free(int c) { on[c] = 0; }
void aica_stream_stop(int c) { on[c] = 0; }
static uint32_t snd_mem_malloc(uint32_t n) { static uint32_t a = 0x10000; a += n; return a - n; } static void snd_mem_free(uint32_t a) { (void)a; }
static void spu_memload(uint32_t d, const void *s, size_t n) { (void)d; (void)s; (void)n; }
static void (*vb)(uint32_t, void *); static int vblank_handler_add(void (*f)(uint32_t, void *), void *d) { (void)d; vb = f; return 0; }
static void *dc_vm_anon_carve_(void) { return NULL; }
#define dc_vm_anon_carve(...) dc_vm_anon_carve_()
#define dc_vm_anon_uncarve(p) 0
#define DC_CRUMB(...) ((void)0)
#define dc_perf_add(...) ((void)0)
#include "ast.inc"
static uint32_t endsmp, rate; static int drive = 1;
static int rd(void *x, uint32_t off, void *d, uint32_t n) {
    (void)x; memset(d, 0x80, n);
    if (!off) { ast_hdr_t h = { "AST1", 2, 0, 2, rate, endsmp, 0, 0, AST_BLOCK, 2048, endsmp / AST_BLOCK + 1, 0, 0, 0, 0, 0, 0x10, 0, 9, rate }; memcpy(d, &h, n < sizeof h ? n : sizeof h); }
    return (int)n;
}
static int av(void *x, uint32_t e) { (void)x; (void)e; return drive; }
int main(void) {
    int bad = 0; static const uint32_t R[4] = { 48000, 32000, 24000, 44100 };
    for (int k = 0; k < 24; k++) {
        srand((unsigned)k); T = 1000000; rate = R[k & 3]; endsmp = rate * 40u + (uint32_t)rand() % 9000; nread = nsettled = 0; drive = 1;
        const int stall = k & 4, late = k & 8, pause = k >= 16; memset(&aica_ast_stats, 0, sizeof aica_ast_stats);
        aica_ast_t *p = aica_ast_open(rd, NULL); aica_ast_set_avail(p, av); aica_ast_start(p, 256);
        const int c = p->ch[0]; const uint64_t t0 = T; uint64_t nv = T, np = T, sw = T, pz = T + 3000000, paused_us = 0; double real = 0, over = 0, low = 1e9; int alive = 1; int64_t emax = 0;
        while (alive && T - t0 < 120000000) {
            T += 500; const double d = on[c] ? cps[c] * 500e-6 : 0;
            real += d; for (int q = c; q < c + 2; q++) cur[q] = fmod(cur[q] + (on[q] ? cps[q] * 500e-6 : 0), RING_SMP);
            const double ahead = (double)p->written - (double)p->rbase - real;
            if (!muted[c] && !p->done_src) { if (-ahead > over) over = -ahead; if (drive && T - sw > 500000 && ahead < low) low = ahead; }
            if (muted[c]) paused_us += 500;
            if (stall && T >= sw + (drive ? 4000000 : 0) && rand() % 2000 == 0) { drive ^= 1; sw = T; }
            if (T >= nv) { nv += 16683; vb(0, NULL); }
            if (pause && T >= pz) { pz = T + 1000000 + (uint64_t)rand() % 3000000; aica_ast_pause(p, !p->paused); }
            if (T >= np) { np = T + 20000 + (late ? (uint64_t)rand() % 80000 : 0); alive = aica_ast_poll(p); }
            const int64_t e = (int64_t)real - (int64_t)p->played; if (!p->overruns && (e < 0 ? -e : e) > emax) emax = e < 0 ? -e : e;
        }
        const double dur = (double)(T - t0 - paused_us) / 1e6, want = (endsmp - paused_us / 1e6 * 172.3) / rate;   /* (a parked stream crawls on) */
        const int f = alive || over > 0 || aica_ast_stats.pos_back || aica_ast_stats.pos_resets || (!stall && p->underruns) || (!stall && !late && low < 4.0 * AST_BLOCK) || fabs(dur - want) > 0.25;
        printf("%5u Hz%s%s%s: %5.1f reads/s, end after %.2f s of %.2f, parks %u, least ahead %.0f blocks/100, position behind by at most %lld samples, rate error %d..%d%s\n", rate, stall ? " drive stalls" : "", late ? " late polls" : "", pause ? " pauses" : "",
               nread / ((T - t0) / 1e6), dur, want, p->underruns, low / AST_BLOCK * 100, (long long)emax, aica_ast_stats.err_min, aica_ast_stats.err_max, f ? "  FAULT" : "");
        bad |= f; aica_ast_close(p);
    }
    puts(bad ? "host_ast_pos: FAIL" : "host_ast_pos: PASS"); return bad;
}
