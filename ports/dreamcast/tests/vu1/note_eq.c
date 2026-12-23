/* A noted init (dc_vu1.c note_init) == the init run at once: registers, VU memory, TPC / TOP / ITOP, VIF1 state and the PRMODE writes at every point where
 * the registers are asked for; uploads known by address (dc_vu1_prog) == the micro memory map by a clear and a fill of 2048 entries.  The game's
 * image at its own addresses, random constants.  TEST ONLY, host; from the port root:
 *   gcc -O1 -ffp-contract=off -frounding-math -w -DDC_VU1_NO_TRACE -Isrc/platform tests/vu1/note_eq.c src/platform/dc_vu1_native.c src/platform/dc_vu1_native2.c \
 *     src/platform/dc_sd.c build-vu1/obj/vu1_gen_*.o -lm -o build-vu1/note_eq && build-vu1/note_eq <SLUS_218.46> */
#define dc_dma_chain_serial test_serial
#include "../../src/platform/dc_vu1.c"
#include <sys/mman.h>
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32]; const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
static uint32_t h, prm, n_noted;
static void hw(const void *p, size_t n) { const uint32_t *w = p; for (n /= 4; n; n--) h = (h ^ *w++) * 16777619u; }
int gs_pvr_prmode(uint32_t v) { prm = v & 0x7FF; return 1; }
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { if (qwc == 2 && (uint8_t)p[3] == 0x1B) prm = p[2] & 0x7FF; else hw(p, qwc * 16); }
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *a, const struct dc_nnmesh_pk *t, uint32_t n, const uint32_t **p, const uint32_t o[2]) { return 0; }
uint32_t dc_skin_run(dc_vu1_t *v, uint32_t f, const uint32_t *a, uint32_t n, uint32_t b, const struct dc_nm1_sk *r, const uint32_t t[2]) { return 0; }
static uint32_t rs; static uint32_t rn(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static float rf(void) { const uint32_t r = rn(); return r % 9 == 0 ? 0.0f : r % 9 == 1 ? -0.0f : ((int)(r & 0xFFFF) - 32768) * 0.013f; }
static const uint32_t *pr[512]; static uint32_t np;
static uint16_t ref[2048];
static void ref_up(uint32_t a, uint32_t n, int idx) {
    for (uint32_t i = 0; i < n; i++) { const uint16_t o = ref[(a + i) & 2047]; if (o != 0xFFFF) for (int j = 0; j < 2048; j++) if (ref[j] == o) ref[j] = 0xFFFF; }
    if (idx >= 0) for (uint32_t i = 0; i < n; i++) ref[(a + i) & 2047] = (uint16_t)idx;
}
static uint32_t cl = 4, wl = 4;
static void cons(uint32_t ad, uint32_t n) {
    uint32_t w[4 * 40]; w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = 0x6C000000u | n << 16 | ad;
    for (uint32_t i = 0; i < 4 * n; i++) ((float *)w)[4 + i] = rf();
    if (dc_vu1_packet(w, n + 1, &cl, &wl) != DC_PKT_CONST) abort();
}
static uint32_t bad_map;
static uint32_t out[1 << 20], nout;
/* the registers the init of `kind` sets (another program's leftovers in the others are nobody's): the words equal after it from two different states */
static uint8_t sets[4][offsetof(dc_vu1_t, mem) / 4];
static void sets_find(void) {
    static dc_vu1_t t[2];
    for (int k = 0; k < 4; k++) {
        for (int j = 0; j < 2; j++) {
            for (size_t i = 0; i < sizeof t[j] / 4; i++) ((float *)&t[j])[i] = i < offsetof(dc_vu1_t, mem) / 4 ? 3.0f + i + 100000.0f * j : 1.0f + i % 977;
            memset(t[j].vf[0], 0, 16); t[j].vf[0][3] = 1.0f; t[j].vi[0] = 0; dc_vu1_kgen++;
            dc_vu1n_init_regs(&t[j], k);
        }
        for (size_t i = 0; i < sizeof sets[k]; i++) sets[k][i] = ((uint32_t *)&t[0])[i] == ((uint32_t *)&t[1])[i];
    }
}
static int kind;
static void snap(void) { h = 2166136261u; for (size_t i = 0; i < sizeof sets[0]; i++) if (sets[kind][i]) hw((uint32_t *)&dc_vu1 + i, 4);
    hw(&dc_vu1.tpc, 4); hw(&dc_vu1.tops, 4); hw(&dc_vu1.itop, 4); hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&vif, sizeof vif); hw(&prm, 4); out[nout++] = h; }
static void pass(const int note, const uint32_t seed) {
    rs = seed; nout = 0; dc_vu1_init(); memset(&dc_vu1, 0, sizeof dc_vu1); dc_vu1.vf[0][3] = 1.0f; memset(&ng, 0, sizeof ng); dc_vu1_kgen += 5; memset(ref, 0xFF, sizeof ref); prm = 0; dc_vu1_native_on = 1;
    memset(note_k, note ? 0 : 1, sizeof note_k);
    for (uint32_t i = 0; i < 40000; i++) {
        const uint32_t r = rn() % 16;
        if (r == 5 && rn() % 8 == 0) {               /* words without a translation, anywhere: they take out what they touch */
            uint32_t w[1 + 512]; const uint32_t k = 1 + rn() % 256, a = rn() & 0x7FF;
            for (uint32_t j = 0; j < 2 * k; j++) w[1 + j] = rn();
            dc_vu1_vifcode(0x4A000000u | (k & 0xFF) << 16 | a, w + 1, 2 * k); ref_up(a, k, -1);
        }
        if (r < 4) {
            const uint32_t *p = pr[rn() % 4 ? rn() % np : rn() % 6 * 7 % np], n = p[0] & 0xFFFF, d = p[7];
            if (dc_vu1_prog(p + 4, n) != 1) abort();
            const uint32_t k = d >> 16 & 0xFF ? d >> 16 & 0xFF : 256;
            ref_up(d & 0xFFFF, k, find_prog(hash_chunk(d & 0xFFFF, p + 8, 2 * k)));
            for (uint32_t a = 0; a < 2048; a++) bad_map += ref[a] != prog_at(a) || ref[a] != prog_at(a + 2048);
        } else if (r < 6) cons(508, 4); else if (r == 6) cons(1016, 8); else if (r == 7) cons(496, 4 + rn() % 5);
        else if (r == 8) { cons(218, 2); cons(730, 2); cons(1008, 4); } else if (r == 9) { cons(506, 2); const uint32_t w[4] = { 0x20000000u, rn(), 0, 0 }; dc_vu1_packet(w, 1, &cl, &wl); }
        if (r >= 8 && prog_at(0) != SEG_NONE) {
            dc_vq_t *const m = dc_vu1.mem;           /* the PRMODE packet, the clip words */
            m[504].u[0] = 0x8001; m[504].u[1] = 0x10000000u; m[504].u[2] = 0xE; m[504].u[3] = 0; m[505].u[0] = rn() & 0x7FF; m[505].u[1] = 0; m[505].u[2] = 0x1B; m[505].u[3] = 0;
            const uint32_t w[4] = { 0x03000000u | rn() % 200, 0x02000000u | rn() % 200, 0x14000000u, 0 }, key = dc_vu1_progs[prog_at(0)].key;
            if ((kind = dc_vu1n_init_kind(key)) < 0) continue;
            if (dc_vu1_packet(w, 1, &cl, &wl) != DC_PKT_INIT) abort();
            if (note && dc_vu1_noted) n_noted++;
            const uint32_t q = rn() % 4;
            if (q < 2) { if (q) dc_vu1_vifcode(0x06000000u, NULL, 0); dc_vu1_sync(); snap(); }
            else { h = 2166136261u; hw(dc_vu1.mem, sizeof dc_vu1.mem); hw(&dc_vu1.tpc, 4); hw(&dc_vu1.tops, 4); hw(&vif, sizeof vif); hw(&prm, 4); out[nout++] = h; }
        }
    }
}
int main(int c, char **v) {
    FILE *f = fopen(v[1], "rb"); if (!f) return 2;
    uint8_t *im = mmap((void *)0xD0000, 0x7A3000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (im != (void *)0xD0000) { perror("mmap"); return 2; }
    fseek(f, 0x200, SEEK_SET); if (fread(im, 1, 0x7A2C00, f) != 0x7A2C00) return 2;
    for (uint32_t a = 0x6FF200; a < 0x818000; a += 16) {
        const uint32_t *p = (const uint32_t *)(uintptr_t)a, q = p[0] & 0xFFFF, d = p[7], k = d >> 16 & 0xFF ? d >> 16 & 0xFF : 256;
        if (d >> 24 == 0x4A && !(p[4] | p[5] | p[6]) && q == (2 * k + 4 + 3) / 4 && np < 512) pr[np++] = p;
    }
    sets_find();
    for (int k = 0; k < 4; k++) { unsigned q = 0; for (size_t i = 0; i < sizeof sets[k]; i++) q += sets[k][i]; printf("init %d sets %u register words\n", k, q); }
    static uint32_t o2[1 << 20]; uint32_t bad = 0, n = 0;
    for (uint32_t s = 1; s <= 8; s++) {
        pass(0, s * 7919); memcpy(o2, out, sizeof out[0] * nout); const uint32_t n1 = nout;
        pass(1, s * 7919); if (n1 != nout) bad++;
        for (uint32_t i = 0; i < nout; i++) if (o2[i] != out[i]) { if (!bad) printf("seed %u snapshot %u of %u\n", s, i, nout); bad++; }
        n += nout;
    }
    printf("note_eq: %u programs, %u noted inits, %u snapshots, %u differing; micro memory map: %u differing; asked for after a change %u; words %u\n", np, n_noted, n, bad, bad_map, note_lost, pk_bad);
    return (bad | bad_map) != 0 || !n_noted;
}
