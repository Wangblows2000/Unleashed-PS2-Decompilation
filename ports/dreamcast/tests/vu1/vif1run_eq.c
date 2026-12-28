/* VIF1 code-run regression: random VIF1 streams (UNPACK of every format, STCYCL / STMOD / STMASK / STROW / STCOL / BASE /
 * OFFSET / ITOP / MSCAL / MSCNT / MPG / NOP / FLUSH / MARK / DIRECT / an unhandled code) cut into qword DMA packets,
 * fed through a copy of dc_ps2hw.c vif_stream: mode 0 its per-code path only (vif_payload_words -> vif_dispatch ->
 * dc_vu1_vifcode), mode 1 with the dc_vu1_vif1_run hook, mode 2 through dc_ps2hw.c's packet entry (vif1_packet:
 * dc_vu1_vif1_run first, vif_stream from the code it stops at, without calling it again; integration19).  After every packet: VU1 data memory, VIF / VU1 counters,
 * the HW report counters, snooped STCYCL, GIF bytes.  TEST ONLY.  Both modes must print the same lines:
 *   cc -O1 -w -DDC_VU1_NO_TRACE -Isrc/platform tests/vu1/vif1run_eq.c src/platform/dc_vu1.c -lm -o build-vu1/vif1run_eq
 *   build-vu1/vif1run_eq 0 > a.txt; build-vu1/vif1run_eq 1 > b.txt; build-vu1/vif1run_eq 2 > c.txt; cmp a.txt b.txt;
 *   cmp a.txt c.txt */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include <stdint.h>
volatile uint32_t dc_vu1_ta_sopen;   /* dc_vu1_native.c (not linked here): no TA batch is ever open */
__attribute__((weak)) volatile uint32_t dc_vu1_ta_sopen;   /* defined in dc_vu1_native.c, which this link may leave out */
/* dc_strip.c (not linked here): no native mesh runs in this test, so nobody may ask it */
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t **p, const uint32_t t[2]) { abort(); }
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t t[2]) { abort(); }

static uint32_t gif_h = 2166136261u, gif_qw;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    const uint8_t *b = (const uint8_t *)p;
    for (uint32_t i = 0; i < qwc * 16; i++) gif_h = (gif_h ^ b[i]) * 16777619u;
    gif_qw += qwc;
}
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
const dc_vu1_prog_t dc_vu1_progs[1]; const unsigned dc_vu1_nprogs = 0;

/* ---- copy of dc_ps2hw.c's VIF1 stream state machine (unit 1) and its counters */
static struct { unsigned vif[0x80], vif_bytes_unpack, mpg_bytes, direct_qw, bad, split, staged_words; } st;
typedef struct { uint32_t code, need, got, direct, cl, wl; uint32_t buf[1024] __attribute__((aligned(16))); } vif_state_t;
static vif_state_t vs = { .cl = 1, .wl = 1 };
static int fused;
static uint32_t vif_payload_words(const vif_state_t *s, uint32_t code) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, cl = s->cl, wl = s->wl ? s->wl : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (cl < wl) reads = (n / wl) * cl + ((n % wl) < cl ? (n % wl) : cl);
        return (reads * bits + 31) / 32;
    }
    switch (cmd) {
    case 0x20: return 1;
    case 0x30: case 0x31: return 4;
    case 0x4A: return (num ? num : 256) * 2;
    default: return 0;
    }
}
static void vif_dispatch(uint32_t code, const uint32_t *data, uint32_t words) {
    uint32_t cmd = (code >> 24) & 0x7F;
    int n = dc_vu1_vifcode(code, data, words);
    if (n < 0 && cmd != 0x00) st.bad++;
    if (cmd == 0x4A) st.mpg_bytes += words * 4;
    else if (cmd >= 0x60) st.vif_bytes_unpack += words * 4;
}
static void vif_stream(const uint32_t *w, uint32_t nwords, int ran) {
    vif_state_t *s = &vs;
    while (nwords) {
        if (s->direct) {
            uint32_t q = nwords / 4;
            if (!q) { st.bad++; return; }
            if (q > s->direct) q = s->direct;
            st.direct_qw += q; dc_gif_stream((const uint64_t *)w, q);
            s->direct -= q; w += q * 4; nwords -= q * 4;
            continue;
        }
        if (s->need && !s->got && nwords >= s->need) {
            uint32_t n = s->need; s->need = 0;
            vif_dispatch(s->code, w, n); w += n; nwords -= n;
            continue;
        }
        if (s->need) {
            uint32_t take = s->need - s->got;
            if (take > nwords) take = nwords;
            memcpy(s->buf + s->got, w, take * 4);
            st.staged_words += take;
            s->got += take; w += take; nwords -= take;
            if (s->got == s->need) { s->need = 0; vif_dispatch(s->code, s->buf, s->got); }
            continue;
        }
        if (fused && !ran) {
            uint32_t k = dc_vu1_vif1_run(w, nwords, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl);
            w += k; nwords -= k;
            if (!nwords) break;
        }
        ran = 0;
        uint32_t code = *w++, cmd = (code >> 24) & 0x7F, imm = code & 0xFFFF; nwords--;
        st.vif[cmd >= 0x60 ? 0x60 : cmd]++;
        if (cmd == 0x01) { s->cl = imm & 0xFF; s->wl = (imm >> 8) & 0xFF; }
        if (cmd == 0x50 || cmd == 0x51) {
            s->direct = imm ? imm : 65536;
            while (((uintptr_t)w & 15) && nwords) { w++; nwords--; }
            continue;
        }
        uint32_t dw = vif_payload_words(s, code);
        if (dw <= nwords) { vif_dispatch(code, w, dw); w += dw; nwords -= dw; continue; }
        s->code = code; s->need = dw; s->got = nwords;
        memcpy(s->buf, w, nwords * 4);
        st.split++; st.staged_words += nwords;
        return;
    }
}

static void packet(const uint32_t *w, uint32_t nwords) {   /* one DMA packet (dc_ps2hw.c dma_data / the TTE tag codes) */
    vif_state_t *s = &vs;
    if (fused == 2 && !(s->direct | s->need)) {
        const uint32_t k = dc_vu1_vif1_run(w, nwords, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl);
        if (k < nwords) vif_stream(w + k, nwords - k, 1);
        return;
    }
    vif_stream(w, nwords, 0);
}
static uint32_t rs = 987654321u, gen_bad;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t fnv(const void *p, size_t n) {
    const uint8_t *b = p; uint32_t h = 2166136261u;
    while (n--) h = (h ^ *b++) * 16777619u;
    return h;
}

#define NW (1u << 16)
static uint32_t stream[NW + 64] __attribute__((aligned(16)));
static uint8_t isstart[NW + 64];                     /* a command starts here */

int main(int argc, char **argv) {
    fused = argc > 1 ? atoi(argv[1]) : 0;
    int rounds = argc > 2 ? atoi(argv[2]) : 60;
    dc_vu1_init();
    for (int r = 0; r < rounds; r++) {
        /* one VIF1 stream: commands with their payloads; DIRECT data qword-aligned (the stream base is) */
        uint32_t n = 0;
        vif_state_t g = { .cl = vs.cl, .wl = vs.wl };                                      /* the stream's STCYCL */
        memset(isstart, 0, sizeof isstart);
        while (n < NW - 1200) {
            isstart[n] = 1;
            uint32_t k = rnd() % 24, code, pay = 0;
            if (k == 0) { code = 0x01000000u | (rnd() % 6) | ((rnd() % 6) << 8); g.cl = code & 0xFF; g.wl = (code >> 8) & 0xFF; }   /* STCYCL */
            else if (k == 1) code = 0x05000000u | ((rnd() & 7) == 0 ? rnd() % 3 : 0);         /* STMOD */
            else if (k == 2) { code = 0x20000000u; pay = 1; }                                  /* STMASK */
            else if (k == 3) { code = 0x30000000u | (rnd() & 1) << 24; pay = 4; }             /* STROW / STCOL */
            else if (k == 4) code = 0x03000000u | (rnd() & 0x3FF);                             /* BASE */
            else if (k == 5) code = 0x02000000u | (rnd() & 0x3FF);                             /* OFFSET */
            else if (k == 6) code = 0x04000000u | (rnd() & 0x3FF);                             /* ITOP */
            else if (k == 7) code = ((rnd() & 1) ? 0x14000000u : 0x17000000u) | (rnd() & 0x7FF);   /* MSCAL / MSCNT */
            else if (k == 8) { uint32_t m = 1 + rnd() % 6; code = 0x4A000000u | m << 16 | (rnd() & 0x7FF); pay = 2 * m; }   /* MPG */
            else if (k == 9) code = (rnd() & 1) ? 0 : ((rnd() & 1) ? 0x11000000u : 0x07000000u | (rnd() & 0xFFFF));  /* NOP, FLUSH, MARK */
            else if (k == 10 && (rnd() & 3) == 0) { code = 0x08000000u; gen_bad++; }           /* unhandled */
            else if (k == 11) {                                                                /* DIRECT */
                uint32_t q = 1 + rnd() % 4;
                while ((n & 3) != 3) { stream[n++] = 0; isstart[n] = 1; }                                        /* NOPs: data starts at a qword */
                stream[n++] = 0x50000000u | q;
                while (n & 3) stream[n++] = rnd();
                for (uint32_t i = 0; i < 4 * q; i++) stream[n++] = rnd();
                continue;
            } else {                                                                           /* UNPACK */
                uint32_t cmd = 0x60 | (rnd() & 0x1F);
                if ((cmd & 3) == 3 && (cmd & 0x0C) != 0x0C) cmd = (cmd & ~3u) | 2;
                if ((rnd() & 3) && (cmd & 0x10)) cmd &= ~0x10u;
                uint32_t num = (rnd() & 15) ? rnd() % 40 : rnd() % 256;
                code = (cmd << 24) | num << 16 | (rnd() & 0xFFFF);
                stream[n++] = code;
                pay = vif_payload_words(&g, code);
                for (uint32_t i = 0; i < pay; i++) stream[n++] = rnd();
                continue;
            }
            stream[n++] = code;
            for (uint32_t i = 0; i < pay; i++) stream[n++] = (k == 2 && (rnd() & 1)) ? 0 : rnd();
        }
        while (n & 3) stream[n++] = 0;
        /* qword DMA packets of 1-24 qwords; some qwords holding two command starts as two 2-word TTE-style tag code
         * packets (the stream stays qword aligned; DIRECT data is never in a 2-word packet, as with real DMA) */
        uint32_t pos = 0, pk = 0;
        while (pos < n) {
            uint32_t len = 4 * (1 + rnd() % 24);
            if (pos + len > n) len = n - pos;
            if ((rnd() & 3) == 0 && isstart[pos] && isstart[pos + 2] && pos + 4 <= n) { packet(stream + pos, 2); packet(stream + pos + 2, 2); len = 4; }
            else packet(stream + pos, len);
            pos += len;
            printf("%d %u %08x %u %u %u %u %u %u %08x %u %u %u %u %u %u %u %08x %u %u %u\n", r, pk++,
                   fnv(dc_vu1.mem, sizeof dc_vu1.mem), dc_vu1_stats.unpack, dc_vu1_stats.mscal, dc_vu1_stats.runs,
                   dc_vu1_stats.dispatch_miss, dc_vu1_stats.mpg, (unsigned)dc_vu1_kgen, fnv(st.vif, sizeof st.vif),
                   st.vif_bytes_unpack, st.mpg_bytes, st.direct_qw, st.bad, st.split, st.staged_words,
                   (unsigned)(vs.cl | vs.wl << 8), gif_h, gif_qw, vs.need, vs.direct);
        }
    }
    /* a desynchronised stream (garbage read as codes) would show as bad != generated unhandled codes */
    fprintf(stderr, "vif1run_eq: mode %d: unhandled codes generated %u, bad %u, split %u, DIRECT qw %u, UNPACK %u\n", fused,
            gen_bad, st.bad, st.split, st.direct_qw, dc_vu1_stats.unpack);
    return st.bad != gen_bad;
}
