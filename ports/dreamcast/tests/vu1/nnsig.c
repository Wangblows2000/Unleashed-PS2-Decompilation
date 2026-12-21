/* Proof of the NN mesh registry's signature (src/platform/dc_nnmesh.c dc_nnmesh_sig) on the real mesh packets of the
 * corpora: tests/vu1/nntest.sh. TEST ONLY.
 * The reference is the 32-word sampled signature as first shipped (one FNV-1 style chain, sig_ref below). The
 * registry's signature must reject every packet the reference rejects, at a registered packet's address:
 *  - pairs: every two different corpus packets of the same size (a packet of another size fails the size test first);
 *  - edits: every single-word change of every packet, at every word, with three bit patterns (both directions:
 *    the words it reads are exactly the reference's).
 * Negative controls: the same checks on 16 / 8 evenly sampled words (fewer words per hit) must find misses, or the
 * proof has no teeth.  Usage: nnsig corpus.vmc...  (exit 0: proved; 1: a miss or a control not seen) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vmc.h"

uint32_t dc_nnmesh_sig(const uint32_t *w, uint32_t nwords);

static uint32_t sig_k(const uint32_t *w, uint32_t nwords, uint32_t K) {   /* K words every nwords / K, + the last */
    uint32_t h = nwords * 2246822519u, i = 0;
    const uint32_t step = nwords / K ? nwords / K : 1u;
    for (uint32_t k = 0; k < K && i < nwords; k++, i += step) h = (h ^ w[i]) * 16777619u;
    return h ^ w[nwords - 1];
}
static uint32_t sig_ref(const uint32_t *w, uint32_t n) { return sig_k(w, n, 32); }
static uint32_t sig_16(const uint32_t *w, uint32_t n) { return sig_k(w, n, 16); }
static uint32_t sig_8(const uint32_t *w, uint32_t n) { return sig_k(w, n, 8); }
typedef uint32_t (*sig_fn)(const uint32_t *, uint32_t);

typedef struct { uint32_t *w, n; } pk_t;
static pk_t *pk; static uint32_t npk, cap;
static int cmp_pk(const void *a, const void *b) {
    const pk_t *x = a, *y = b;
    return x->n != y->n ? (x->n < y->n ? -1 : 1) : memcmp(x->w, y->w, 4 * (size_t)x->n);
}

/* misses: pairs / edits the reference rejects and f accepts (rev: f rejects, the reference accepts) */
static void check(sig_fn f, unsigned long *pairs, unsigned long *pmiss, unsigned long *edits, unsigned long *emiss, unsigned long *erev) {
    static const uint32_t pat[3] = { 1u, 0x80000000u, 0x00010000u };
    *pairs = *pmiss = *edits = *emiss = *erev = 0;
    for (uint32_t i = 0; i < npk; i++)
        for (uint32_t j = i + 1; j < npk && pk[j].n == pk[i].n; j++) {
            ++*pairs;
            if (sig_ref(pk[i].w, pk[i].n) != sig_ref(pk[j].w, pk[j].n) && f(pk[i].w, pk[i].n) == f(pk[j].w, pk[j].n)) ++*pmiss;
        }
    for (uint32_t i = 0; i < npk; i++) {
        uint32_t *const w = pk[i].w, n = pk[i].n;
        const uint32_t r0 = sig_ref(w, n), f0 = f(w, n);
        for (uint32_t p = 0; p < n; p++)
            for (int b = 0; b < 3; b++) {
                w[p] ^= pat[b];
                const int rr = sig_ref(w, n) != r0, fr = f(w, n) != f0;
                w[p] ^= pat[b];
                ++*edits; *emiss += rr && !fr; *erev += fr && !rr;
            }
    }
}

int main(int argc, char **argv) {
    for (int a = 1; a < argc; a++) {
        FILE *fp = fopen(argv[a], "rb");
        if (!fp) { printf("nnsig: cannot open %s\n", argv[a]); return 1; }
        fseek(fp, 0, SEEK_END); const long sz = ftell(fp); fseek(fp, 0, SEEK_SET);
        uint8_t *blob = aligned_alloc(16, ((size_t)sz + 15) & ~(size_t)15);
        if (fread(blob, 1, (size_t)sz, fp) != (size_t)sz) { printf("nnsig: short read %s\n", argv[a]); return 1; }
        fclose(fp);
        const vmc_hdr_t *h = (const vmc_hdr_t *)blob;
        if (memcmp(h->magic, "VMC1", 4) || h->version != 1) { printf("nnsig: %s is not a corpus\n", argv[a]); return 1; }
        vmc_t v = { .base = blob, .h = h, .m = (const vmc_mesh_t *)(blob + h->off_mesh), .s = (const vmc_stream_t *)(blob + h->off_stream) };
        for (uint32_t i = 0; i < h->nmesh; i++) {
            uint32_t n; const uint32_t *w = vmc_stream(&v, v.m[i].s_mesh, &n);
            if (!n) continue;
            if (npk == cap) pk = realloc(pk, (cap = cap ? 2 * cap : 256) * sizeof *pk);
            pk[npk].w = malloc(4 * (size_t)n); memcpy(pk[npk].w, w, 4 * (size_t)n); pk[npk++].n = n;
        }
    }
    if (!npk) { printf("nnsig: no packets\n"); return 1; }
    qsort(pk, npk, sizeof *pk, cmp_pk);
    uint32_t u = 1;   /* distinct packets */
    for (uint32_t i = 1; i < npk; i++) if (cmp_pk(&pk[i], &pk[u - 1])) pk[u++] = pk[i];
    npk = u;
    int rc = 0;
    static const struct { const char *name; sig_fn f; int control; } c[3] = {
        { "dc_nnmesh_sig", dc_nnmesh_sig, 0 }, { "16 words (control)", sig_16, 1 }, { "8 words (control)", sig_8, 1 } };
    for (int k = 0; k < 3; k++) {
        unsigned long pairs, pmiss, edits, emiss, erev;
        check(c[k].f, &pairs, &pmiss, &edits, &emiss, &erev);
        const int bad = c[k].control ? !(pmiss && emiss) : (pmiss || emiss || erev);
        printf("nnsig %s: %u packets, %lu same-size pairs: %lu missed; %lu one-word edits: %lu missed, %lu extra -> %s\n", c[k].name, npk,
               pairs, pmiss, edits, emiss, erev, c[k].control ? (bad ? "NOT SEEN" : "seen") : (bad ? "FAIL" : "ok"));
        rc |= bad;
    }
    return rc;
}
