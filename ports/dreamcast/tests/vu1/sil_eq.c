/* The silhouette programs' native mesh packets, skipped while the draw state is off-target (dc_vu1.c nm_sil), against the
 * same packets run strip by strip.  TEST ONLY; tests/vu1/sil_eq.sh builds it with the work tree's dc_vu1.c and with a copy
 * that skips nothing, dumps both and compares (sil_eq -c REF NEW).
 * Per mesh, after its constants: 0 the packet drawn; 1, 2 off-target; 3 drawn again (what they left behind is what the next batch
 * reads); 4 off-target; 5 drawn and 6 off-target after the constants again (MSCAL 0); 7 drawn.  Off-target: registers, VU memory outside the two TOP
 * buffers and the library's scratch (TOP + 224 ..), double buffer, and the GS packets = the PRMODE packet, then the end of the reference's.  Drawn: also the whole
 * GIF stream and the TA entries.  Left out of the registers: VI14 (the library's first
 * instruction, 1024, writes it),
 * VF18.w (loaded at 1058, 1464, 1496, 1528, 1560) and mem[220].z (its clip set-up): the library's own.  The reference asks whether the state is off-target before every batch, as in the game after the first one. */
#define OFF(ph) ((ph) == 1 || (ph) == 2 || (ph) == 4 || (ph) == 6)
#define VF(r, n) (((dc_vu1_t *)(r))->vf[n])
#define VI(r, n) (((dc_vu1_t *)(r))->vi[n])
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_sd.h"
#include "vmc.h"
#include "dc_nnmesh.h"
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
void dc_vu1_ta_close(void);
uint32_t ta_stub_hash(uint32_t *nent); void ta_stub_eol(void); extern int ta_stub_off;
const uint32_t *ta_stub_pool(uint32_t *);
#define GQ (1u << 16)
typedef struct { uint32_t mesh, ph, key, gq, tn, th, tops; uint8_t regs[offsetof(dc_vu1_t, mem)]; dc_vq_t mem[1024]; } rec_t;
static uint64_t g[2 * GQ]; static uint32_t gq;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    dc_vu1_ta_close(); ta_stub_eol();
    if (gq + qwc > GQ) { fprintf(stderr, "sil_eq: GIF buffer\n"); exit(2); }
    memcpy(g + 2 * gq, p, 16 * qwc); gq += qwc;
}
static uint32_t fnv(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static int cmp(const char *fa, const char *fb) {
    FILE *a = fopen(fa, "rb"), *b = fopen(fb, "rb");
    static rec_t x, y; static uint64_t gx[2 * GQ], gy[2 * GQ];
    static struct { uint32_t reg[sizeof x.regs / 4], key, n[2], bad, gx, gy, out; } t[64];
    uint32_t bad = 0;
    if (!a || !b) return 2;
    while (fread(&x, sizeof x, 1, a) == 1) {
        if (fread(&y, sizeof y, 1, b) != 1 || x.mesh != y.mesh || x.ph != y.ph || fread(gx, 16, x.gq, a) != x.gq || fread(gy, 16, y.gq, b) != y.gq) { printf("sil_eq: records\n"); return 1; }
        const int off = OFF(x.ph);
        VI(x.regs, 14) = VI(y.regs, 14) = 0;
        if (off) { x.mem[220].u[2] = y.mem[220].u[2]; VF(x.regs, 18)[3] = VF(y.regs, 18)[3]; }
        const uint32_t dup = !off && y.gq >= 4 && y.gq > x.gq && !memcmp(gy, gy + 4, 32) ? 2 : 0;       /* the PRMODE packet once more */
        int k = 0, e = 0; uint32_t mem = 0;
        while (t[k].key && t[k].key != x.key) k++;
        t[k].key = x.key; t[k].n[off]++; t[k].gx += off ? x.gq : 0; t[k].gy += off ? y.gq : 0;
        if (memcmp(x.regs, y.regs, sizeof x.regs)) e |= 1;
        const int rigid = x.key == 0x755c86fc || x.key == 0x4b85353b;   /* (skinned: the bones are in there) */
        for (uint32_t i = 0; i < 1024; i++) if (memcmp(&x.mem[i], &y.mem[i], 16)) {     /* TOP 0 / 512: up to the constants; the library's pieces at TOP + 224 */
            const uint32_t o = i & 511; if (o < 218 || (rigid && o >= 224 && o < 496)) mem++; else e |= 2;
        }
        t[k].out += mem;
        if (x.tops != y.tops) e |= 4;
        if (!off && (x.gq != y.gq - dup || memcmp(gx, gy + 2 * dup, 16 * x.gq))) e |= 8;
        if (!off && (x.tn != y.tn || x.th != y.th)) e |= 16;
        if (off && (y.gq > x.gq || (y.gq && (memcmp(gx, gy, 16 * 2) || memcmp(gx + 2 * (x.gq - (y.gq - 2)), gy + 4, 16 * (y.gq - 2)))))) e |= 32;
        if (off && x.tn != y.tn) e |= 64;
        if (e && bad++ < 8) printf("mesh %u phase %u %08x: %s%s%s%s%s%s%s\n", x.mesh, x.ph, x.key, e & 1 ? "registers " : "", e & 2 ? "memory " : "", e & 4 ? "TOP " : "",
                                   e & 8 ? "GIF " : "", e & 16 ? "TA " : "", e & 32 ? "GS packets " : "", e & 64 ? "TA entries off-target" : "");
        if (e & 1) for (size_t j = 0; j < sizeof x.regs; j += 4) t[k].reg[j / 4] += memcmp(x.regs + j, y.regs + j, 4) != 0;
        t[k].bad += e != 0;
    }
    for (int k = 0; t[k].key; k++) printf("sil_eq %08x: %u drawn, %u off-target, %u differing; GIF qwords off-target %u -> %u; dead TOP buffer qwords differing %u\n",
                                          t[k].key, t[k].n[0], t[k].n[1], t[k].bad, t[k].gx, t[k].gy, t[k].out);
    for (int k = 0; t[k].key; k++) for (size_t j = 0; j < sizeof x.regs / 4; j++) if (t[k].reg[j]) {
        if (j < 128) printf("   %08x VF%zu.%c: %u\n", t[k].key, j / 4, "xyzw"[j & 3], t[k].reg[j]);
        else printf("   %08x word %zu (VI%zu): %u\n", t[k].key, j, j - 135, t[k].reg[j]);
    }
    return bad != 0;
}
int main(int argc, char **argv) {
    if (argc == 4 && !strcmp(argv[1], "-c")) return cmp(argv[2], argv[3]);
    FILE *f = fopen(argv[1], "rb"), *d = fopen(argv[2], "wb"); if (!f || !d) return 2;
    fseek(f, 0, SEEK_END); const long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *blob = aligned_alloc(16, (size_t)(sz + 15) & ~(size_t)15);
    if (fread(blob, 1, (size_t)sz, f) != (size_t)sz) return 2;
    vmc_t v; if (vmc_open(&v, blob, (uint32_t)sz)) return 2;
    dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    static rec_t r;
    for (uint32_t i = 0; i < v.h->nmesh; i++) for (uint32_t ph = 0; ph < 8; ph++) {
        uint32_t n; const uint32_t *w;
        gq = 0; ta_stub_off = OFF(ph);
        if (!ph) { if (vmc_kick(&v, i, VMC_PATH_VIF)) return 2; }
        else {
            if (ph == 5 || ph == 6) { w = vmc_stream(&v, v.m[i].s_const, &n); if (vmc_feed_vif(w, n)) return 2; }
            w = vmc_stream(&v, v.m[i].s_mesh, &n); if (vmc_feed_vif(w, n)) return 2;
        }
        dc_vu1_ta_close(); dc_vu1_sync();
        const uint32_t *const p = ta_stub_pool(&r.tn);
        static uint32_t done; r.th = fnv(2166136261u, p + 8 * done, 32 * (r.tn - done)); { const uint32_t e = r.tn; r.tn -= done; done = e; }
        r.mesh = i; r.ph = ph; r.key = v.m[i].chunk; r.gq = gq; r.tops = dc_vu1.tops;
        memcpy(r.regs, &dc_vu1, sizeof r.regs); memcpy(r.mem, dc_vu1.mem, sizeof r.mem);
        fwrite(&r, sizeof r, 1, d); fwrite(g, 16, gq, d);
    }
    fclose(d); dc_nnmesh_report();
    return 0;
}
