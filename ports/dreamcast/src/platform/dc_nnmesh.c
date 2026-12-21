/* NN mesh packet registry and runner: see dc_nnmesh.h. Plain C (host tests: tests/vu1/sd.mk nntest).
 *
 * 69 KiB in all: 256 packet entries (32 sets x 8 ways on the packet address: 32 bytes + the 4-byte key), a pool of
 * 3,584 packed batch entries (16 bytes: the static match + a quantised sphere) and the refused set (5 KiB). Sized for
 * the measured working sets (b196p / rn1: Dragon Road ~180 packets / ~4,100 batches, night 0x3C 123 packets / 811
 * batches, refused for want of a way at 16 sets). No game memory is written.
 * Probes (lookup per VIF1 packet, registration per draw) compare the set's 8 keys (one 32-byte line) without a branch
 * per way; a free table entry has nb 0, so the pool scans need no key test.
 * Lifetime of an entry:
 *   1. freed (hook D, dc_nnmesh_freed): a game heap free or layout switch that touches the packet drops it. A page
 *      filter (one bit per 64 KiB page holding a registered packet) keeps the other frees at one test.
 *   2. signature (second guard): 32 words sampled across the packet (codes and vertex data) + its size, checked at
 *      every lookup (chain run): four multiply chains, no loop (dc_nnmesh_sig).
 *   3. LRU: a new packet takes a free way, else the oldest way of its set, and pool room from the least recently used
 *      packets (the pool is compacted first). A packet used within the last NM_HOT registrations is never a victim:
 *      when only such packets are left the new one is refused (it runs through dc_vu1_vif1_run as before) and
 *      remembered with its batch count (nm_ref, 512 packets): for NM_HOT registrations it costs one table probe, and
 *      after that it is parsed again only when a way and the pool room for that many batches can be had (nm_fits:
 *      what nm_room would decide), so a working set larger than the pool neither thrashes nor is parsed per draw.
 *      (b196p DR: 30,213 refusals in 84,035 registrations, each a full code parse: nm_parse 2.7 % of the frame.)
 *   4. draw frequency: every packet (in the table or refused) counts its registrations, halved every NM_HOT
 *      registrations. A refused packet that is drawn more than twice as often as a table packet may take its place
 *      (a table entry saves work per draw, so the pool should hold the most drawn packets; first come first served
 *      left 41 % of DR's mesh draws on the table, rn1). Unknown packets displace only cold ones, as before.
 * A registration of a packet already in the table is the way probe and the stamp: the signature is checked where the
 * table is used (dc_nnmesh_lookup), which frees a stale entry; the next registration parses it again.
 * Parse (once per packet) = dc_vu1.c sd_match_c on every batch, with what depends on the VIF state left to
 * dc_sd_table: the four UNPACKs must address TOP + 0 / 2 / 3 / 4 all relatively (0x8000 | k) or all absolutely with
 * one TOP (kept: dc_sd_table compares it with TOPS); TOP's range / cached constants and the write mask are checked
 * at run time. The table stops at the first thing that is not such a batch; the rest of the packet runs through
 * dc_vu1_vif1_run. A packet without a leading batch takes no entry (remembered among the refused ones).
 * Sphere per batch: centre = the box centre of its positions on a 16-bit grid over the packet's box of centres, radius
 * = the largest distance from the DECODED centre, rounded up to the grid (65535: unknown / not finite -> Inf).
 * Without hook B (dc_sd_table not linked) nothing is registered and lookups miss. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "dc_nnmesh.h"
#include "dc_sd.h"

#ifndef NM_SETS
#define NM_SETS 32u                      /* tests override the sizes (a registry that holds a whole corpus) */
#endif
#define NM_WAYS 8u
#ifndef NM_POOL
#define NM_POOL 3584u
#endif
#define NM_HOT  512u                     /* registrations (about two Dragon Road frames of mesh draws) */
#define NM_REF  512u                     /* refused packets remembered: 256 sets x 2 ways, 4 KiB */

struct dc_nnmesh {                       /* the packet's address: nm_key (NULL = free; nb is 0 then) */
    uint32_t sig;
    uint16_t nwords, nb, first, stamp;   /* batches (0: none memoisable), first pool index, last use (nm_tick) */
    uint16_t use, spare;                 /* registrations, halved every NM_HOT */
    float org[4];                        /* the sphere grid {origin xyz, step}: centre = org + q * step, radius = r * step */
};
typedef dc_nnmesh_pk_t nm_pk_t;
typedef char nm_sizes[sizeof(nm_pk_t) == 16 && sizeof(struct dc_nnmesh) == 32 && NM_WAYS == 8u && NM_POOL <= 65535u ? 1 : -1];
static struct dc_nnmesh nm_tab[NM_SETS * NM_WAYS];
static const uint32_t *nm_key[NM_SETS * NM_WAYS] __attribute__((aligned(32)));   /* the packets (NULL = free) */
/* lookup filter: one bit per packet address hash, set for every key (on insertion; rebuilt from the keys every NM_HOT
 * registrations, so freed keys' bits clear): a clear bit is a miss without the set probe (most VIF1 packets) */
#define NM_FLT 2048u
static uint32_t nm_flt[NM_FLT / 32u];
static inline uint32_t nm_fh(const uint32_t *w) { return (uint32_t)((uint32_t)((uintptr_t)w >> 4) * 0x85EBCA6Bu) >> (32u - 11u); }
static inline void nm_flt_set(const uint32_t *w) { const uint32_t h = nm_fh(w); nm_flt[h >> 5] |= 1u << (h & 31u); }
static void nm_flt_build(void) {
    memset(nm_flt, 0, sizeof nm_flt);
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) if (nm_key[i]) nm_flt_set(nm_key[i]);
}
static nm_pk_t nm_pool[NM_POOL];
static uint32_t nm_used, nm_live;        /* pool: end of the used part, entries owned by live packets */
static uint16_t nm_tick;
static uint32_t nm_pages[16];            /* page filter: bit ((addr >> 16) & 511) */
static struct nm_ref { const uint32_t *w; uint16_t tick, nb; } nm_ref[NM_REF];   /* w NULL = free; nb: its batches (0: none) */
static uint16_t nm_ruse[NM_REF];         /* registrations of the refused packets, halved every NM_HOT */
static uint16_t nm_decay;                /* nm_tick of the last halving */
dc_nnmesh_stats_t dc_nnmesh_stats;

static inline uint32_t nm_set(const uint32_t *w) { return ((uint32_t)(((uintptr_t)w >> 4) * 2654435761u) >> 20) & (NM_SETS - 1u); }
static inline uint32_t nm_age(const struct dc_nnmesh *m) { return (uint16_t)(nm_tick - m->stamp); }
/* the ways of set base b (index into nm_tab / nm_key) holding w as bits (one at most; 0: none): the 8 keys compared
 * without a branch per way, and that bit's way */
static inline uint32_t nm_probe(uint32_t b, const uint32_t *w) {
    const uint32_t *const *const k = &nm_key[b];
    return (uint32_t)(k[0] == w) | (uint32_t)(k[1] == w) << 1 | (uint32_t)(k[2] == w) << 2 | (uint32_t)(k[3] == w) << 3
         | (uint32_t)(k[4] == w) << 4 | (uint32_t)(k[5] == w) << 5 | (uint32_t)(k[6] == w) << 6 | (uint32_t)(k[7] == w) << 7;
}
static inline uint32_t nm_way(uint32_t f) { return (uint32_t)((f & 0xAAu) != 0) | (uint32_t)((f & 0xCCu) != 0) << 1 | (uint32_t)((f & 0xF0u) != 0) << 2; }
static inline void nm_page_set(const uint32_t *w, uint32_t nwords) {
    for (uintptr_t a = (uintptr_t)w >> 16, e = ((uintptr_t)(w + nwords) - 1) >> 16; a <= e; a++) nm_pages[(a >> 5) & 15] |= 1u << (a & 31);
}

/* The words w[k * (nwords / 32)], k < 32 (every word of a shorter packet), and the last word, as four independent
 * multiply chains (word k in chain k & 3) without a loop branch: the multiplies overlap and the lookup hit is one
 * flycast block. Each step and the final merge are bijective in every chain, so a change of one sampled word always
 * changes the result; tests/vu1/nnsig.c: it rejects every same-size corpus packet and every one-word edit the
 * single-chain form (one multiply after the other) rejects. */
uint32_t dc_nnmesh_sig(const uint32_t *w, uint32_t nwords) {
    const uint32_t P = 16777619u, h = nwords * 2246822519u;
    if (__builtin_expect(nwords < 32u, 0)) {
        uint32_t a = h;
        for (uint32_t i = 0; i < nwords; i++) a = (a ^ w[i]) * P;
        return a ^ w[nwords - 1];
    }
    const uint32_t s = nwords >> 5;
    const uint32_t *p = w;
    uint32_t a = h, b = h ^ 0x85EBCA6Bu, c = h ^ 0xC2B2AE35u, d = h ^ 0x27D4EB2Fu;
#pragma GCC unroll 8
    for (uint32_t k = 0; k < 8u; k++) {
        a = (a ^ p[0]) * P; p += s; b = (b ^ p[0]) * P; p += s; c = (c ^ p[0]) * P; p += s; d = (d ^ p[0]) * P; p += s;
    }
    return ((((a * P) ^ b) * P ^ c) * P ^ d) ^ w[nwords - 1];
}

/* sd_at without the VIF: code c addresses TOP + k for the batch's TOP t (DC_NNMESH_REL: relative form) */
static inline int nm_at(uint32_t c, uint32_t k, uint32_t t) {
    return t == DC_NNMESH_REL ? (c & 0x83FFu) == (0x8000u | k) : !(c & 0x8000u) && (c & 0x3FFu) == ((t + k) & 0x3FFu);
}
static inline uint32_t nm_fb(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline int nm_fin(float f) { return (nm_fb(f) & 0x7F800000u) != 0x7F800000u; }
/* words of the colour / normal payload and of the uv payload for n vertices in format fmt (as sd_match_c steps) */
static inline uint32_t nm_colw(uint32_t n, uint32_t fmt) { return !(fmt & DC_SD_SHAPE_L) ? n : (fmt & DC_SD_N16) ? (3 * n + 1) >> 1 : 3 * n; }
static inline uint32_t nm_uvw(uint32_t n, uint32_t fmt) { return (fmt & DC_SD_UV16) ? n : 2 * n; }

/* one batch at p (after its leading NOPs), as sd_match_c: its words through the MSCNT, 0 = not a memoisable batch */
static uint32_t nm_parse(const uint32_t *p, const uint32_t *const e, nm_pk_t *b) {
    if (e - p < 17 || (p[0] & 0x7F00FFFFu) != 0x01000404u) return 0;
    const uint32_t c1 = p[1];
    if (((c1 >> 16) & 0x6FFFu) != 0x6C02u) return 0;
    const uint32_t t = (c1 & 0x8000u) ? DC_NNMESH_REL : c1 & 0x3FFu;
    if (!nm_at(c1, 0, t)) return 0;
    const uint32_t c2 = p[11];
    if ((p[10] & 0x7FFFFFFFu) != 0x01000103u || ((c2 >> 16) & 0x6F00u) != 0x6800u || !nm_at(c2, 2, t)) return 0;
    const uint32_t n = (c2 >> 16) & 0xFFu;
    if (!n) return 0;
    const uint32_t *q = p + 12 + 3 * n;
    if (e - q < 3) return 0;
    uint32_t c = q[0], cm = c1 | c2 | c, fmt;
    if (!nm_at(c, 3, t)) return 0;
    {
        const uint32_t k = (c >> 16) & 0x6FFFu;
        if (k == (0x6E00u | n)) fmt = (c & 0x4000u) ? DC_SD_COL_USN : 0;
        else if (k == (0x6800u | n)) fmt = DC_SD_SHAPE_L;
        else if (k == (0x6900u | n)) fmt = DC_SD_SHAPE_L | DC_SD_N16 | ((c & 0x4000u) ? DC_SD_N_USN : 0);
        else return 0;
    }
    q += 1 + nm_colw(n, fmt);
    if (e - q < 2) return 0;
    c = q[0]; cm |= c;
    if (!nm_at(c, 4, t)) return 0;
    {
        const uint32_t k = (c >> 16) & 0x6FFFu;
        if (k == (0x6500u | n)) fmt |= DC_SD_UV16 | ((c & 0x4000u) ? DC_SD_UV_USN : 0);
        else if (k != (0x6400u | n)) return 0;
    }
    q += 1 + nm_uvw(n, fmt);
    if (q > e) return 0;
    const uint32_t *r = q;
    while (r < e && !(r[0] & 0x7F000000u)) r++;
    if (r >= e || ((r[0] >> 24) & 0x7Fu) != 0x17u || r - q > 255) return 0;
    b->n = (uint8_t)n; b->fmt = (uint8_t)(fmt | ((cm & 0x10000000u) ? DC_NNMESH_MASKED : 0)); b->top = (uint16_t)t;
    b->nz = (uint8_t)(r - q);
    return (uint32_t)(r + 1 - p);
}
/* box centre of a batch's positions (P: 3 floats per vertex); returns max(rm, the sum of the box's sides) */
static float nm_centre(const float *P, uint32_t n, float *c, float rm) {
    float s = 0.0f;
    for (int j = 0; j < 3; j++) {
        float lo = P[j], hi = P[j];
        for (uint32_t i = 1; i < n; i++) { const float x = P[3 * i + j]; if (x < lo) lo = x; if (x > hi) hi = x; }
        c[j] = (lo + hi) * 0.5f; s += hi - lo;
    }
    return s > rm ? s : rm;
}
static inline float nm_dec(const struct dc_nnmesh *m, uint32_t q, int j) { return m->org[j] + (float)q * m->org[3]; }   /* as dc_sd_table decodes */

/* pool compaction: the live packets' blocks slide down in pool order (the blocks are disjoint, so sorting the live
 * entries by their first index gives that order; a Shell sort, not a table scan per block: 256 entries) */
static uint16_t nm_ix[NM_SETS * NM_WAYS];  /* scratch (the registry is single-threaded: no lock anywhere) */
static void nm_compact(void) {
    uint32_t to = 0, n = 0;
    dc_nnmesh_stats.compact++;
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) if (nm_tab[i].nb) nm_ix[n++] = (uint16_t)i;
    static const uint8_t gap[] = { 57, 23, 10, 4, 1 };
    for (uint32_t g = 0; g < sizeof gap; g++)
        for (uint32_t h = gap[g], i = h; i < n; i++) {
            const uint16_t v = nm_ix[i];
            const uint32_t f = nm_tab[v].first;
            uint32_t j = i;
            for (; j >= h && nm_tab[nm_ix[j - h]].first > f; j -= h) nm_ix[j] = nm_ix[j - h];
            nm_ix[j] = v;
        }
    for (uint32_t i = 0; i < n; i++) {
        struct dc_nnmesh *const m = &nm_tab[nm_ix[i]];
        if (m->first != to) { memmove(&nm_pool[to], &nm_pool[m->first], m->nb * sizeof(nm_pk_t)); m->first = (uint16_t)to; }
        to += m->nb;
    }
    nm_used = nm_live = to;
}
static void nm_free(struct dc_nnmesh *m) { nm_live -= m->nb; nm_key[m - nm_tab] = 0; m->nb = 0; }
static inline struct nm_ref *nm_rset(const uint32_t *w) { return &nm_ref[(((uint32_t)(((uintptr_t)w >> 4) * 2654435761u) >> 12) & (NM_REF / 2u - 1u)) * 2u]; }
/* would a packet of nb batches get a way of set s and pool room now? The decisions of dc_nnmesh_register / nm_room
 * without their evictions: a free or cold way, and the hot packets' entries + nb inside the pool. */
/* may table packet m give way to a packet with cu counted registrations? Cold, or drawn less than half as often */
static inline uint32_t nm_weak(const struct dc_nnmesh *m, uint32_t cu) { return (nm_age(m) > NM_HOT) | (2u * m->use < cu); }
static int nm_fits(uint32_t b, uint32_t nb, uint32_t cu) {
    uint32_t way = 0, hot = 0;
    for (uint32_t i = 0; i < NM_WAYS; i++) way |= (uint32_t)(nm_key[b + i] == 0) | nm_weak(&nm_tab[b + i], cu);
    if (!way || nb > NM_POOL) return 0;
    if (nm_live + nb <= NM_POOL) return 1;                 /* the hot entries are a part of the live ones */
    for (uint32_t b2 = 0; b2 < NM_SETS * NM_WAYS; b2 += NM_WAYS) {   /* a set without a branch; a free entry has nb 0 */
#pragma GCC unroll 8
        for (uint32_t i = b2; i < b2 + NM_WAYS; i++) hot += nm_tab[i].nb & (nm_weak(&nm_tab[i], cu) - 1u);
        if (hot + nb > NM_POOL) return 0;
    }
    return 1;
}
/* room for nb pool entries for a packet with cu counted registrations: compaction, then the cold packets (least
 * recently used first), then the least drawn ones that nm_weak allows */
static int nm_room(uint32_t nb, uint32_t cu) {
    if (nb > NM_POOL) return 0;
    if (nm_used + nb <= NM_POOL) return 1;
    for (;;) {
        if (nm_live + nb <= NM_POOL) { nm_compact(); return 1; }
        struct dc_nnmesh *v = 0;
        for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
            struct dc_nnmesh *m = &nm_tab[i];
            if (m->nb && nm_age(m) > NM_HOT && (!v || nm_age(m) > nm_age(v))) v = m;
        }
        if (!v) for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
            struct dc_nnmesh *m = &nm_tab[i];
            if (m->nb && nm_weak(m, cu) && (!v || m->use < v->use)) v = m;
        }
        if (!v) return 0;
        nm_free(v); dc_nnmesh_stats.evict++;
    }
}

static __attribute__((noinline)) void nm_halve(void) {
    nm_decay = nm_tick;
    nm_flt_build();
#pragma GCC unroll 8
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) nm_tab[i].use >>= 1;
#pragma GCC unroll 8
    for (uint32_t i = 0; i < NM_REF; i++) nm_ruse[i] >>= 1;
}
static __attribute__((noinline)) int nm_register(const uint32_t *w, uint32_t nwords, uint32_t sb, struct dc_nnmesh *m);
/* a packet already in the table is the probe and the stamp (a leaf); the rest is nm_register */
int dc_nnmesh_register(const uint32_t *w, uint32_t nwords) {
    dc_nnmesh_stats.reg++;
    if (!w || ((uintptr_t)w & 3) || nwords < 17 || nwords > 0xFFFFu) return 0;
    nm_tick++;
    if (__builtin_expect((uint16_t)(nm_tick - nm_decay) >= NM_HOT, 0)) nm_halve();
    const uint32_t sb = nm_set(w) * NM_WAYS, f = nm_probe(sb, w);
    struct dc_nnmesh *const m = f ? &nm_tab[sb + nm_way(f)] : 0;
    if (m && m->nwords == nwords) {                        /* content: checked by the lookup */
        m->stamp = nm_tick; m->use += m->use < 0xFFFFu;
        return m->nb != 0;
    }
    return nm_register(w, nwords, sb, m);
}
static int nm_register(const uint32_t *w, uint32_t nwords, uint32_t sb, struct dc_nnmesh *m) {
    struct dc_nnmesh *const s = &nm_tab[sb];
    if (m) nm_free(m);                                     /* another packet at this address */
    struct nm_ref *const rs = nm_rset(w), *rf = rs[0].w == w ? &rs[0] : rs[1].w == w ? &rs[1] : 0;
    uint32_t cu = 1;
    if (rf) {
        uint16_t *const u = &nm_ruse[rf - nm_ref];
        if (*u < 0xFFFFu) (*u)++;
        cu = *u;
        if ((uint16_t)(nm_tick - rf->tick) <= NM_HOT) return 0;
        if (rf->nb && !nm_fits(sb, rf->nb, cu)) { rf->tick = nm_tick; dc_nnmesh_stats.defer++; return 0; }   /* still no room: not parsed */
        rf->w = 0;
    }
    const uint32_t sig = dc_nnmesh_sig(w, nwords);
    /* pass 1: the batches (codes only) */
    nm_pk_t tmp;
    uint32_t nb = 0;
    const uint32_t *p = w, *const e = w + nwords;
    for (;;) {
        const uint32_t *q = p;
        while (q < e && !(q[0] & 0x7F000000u)) q++;
        if (q >= e || q - p > 255) break;
        const uint32_t k = nm_parse(q, e, &tmp);
        if (!k) break;
        nb++; p = q + k;
    }
    /* a way: free, else the oldest one unless it is hot */
    if (nb && !m) {
        for (uint32_t i = 0; i < NM_WAYS; i++) if (!nm_key[sb + i]) { m = &s[i]; break; }
        if (!m) {
            m = &s[0];
            for (uint32_t i = 1; i < NM_WAYS; i++) if (nm_age(&s[i]) > nm_age(m)) m = &s[i];
            if (nm_age(m) <= NM_HOT) {                     /* no cold way: the least drawn one, if nm_weak allows */
                m = 0;
                for (uint32_t i = 0; i < NM_WAYS; i++) if (nm_weak(&s[i], cu) && (!m || s[i].use < m->use)) m = &s[i];
            }
            if (m) { nm_free(m); dc_nnmesh_stats.evict++; }
        }
    }
    if (!nb || !m || !nm_room(nb, cu)) {                       /* no batch, or no room: not looked at again for NM_HOT */
        if (nb) dc_nnmesh_stats.full++;
        rf = !rs[0].w ? &rs[0] : !rs[1].w ? &rs[1] : (uint16_t)(nm_tick - rs[0].tick) >= (uint16_t)(nm_tick - rs[1].tick) ? &rs[0] : &rs[1];
        rf->w = w; rf->tick = nm_tick; rf->nb = (uint16_t)(nb > 0xFFFFu ? 0xFFFFu : nb); nm_ruse[rf - nm_ref] = (uint16_t)cu;
        return 0;
    }
    dc_nnmesh_stats.parsed++;
    nm_key[m - nm_tab] = w; nm_flt_set(w); m->sig = sig; m->nwords = (uint16_t)nwords; m->nb = (uint16_t)nb; m->first = (uint16_t)nm_used;
    m->stamp = nm_tick; m->use = (uint16_t)cu;
    m->org[0] = m->org[1] = m->org[2] = 0.0f; m->org[3] = 1.0f;
    nm_page_set(w, nwords);
    /* pass 2: the entries, the box of the batch centres */
    nm_pk_t *const B = &nm_pool[nm_used];
    float lo[3] = { 0, 0, 0 }, hi[3] = { 0, 0, 0 }, c[3], rmax = 0.0f;   /* rmax: the largest box of a batch (sum of its sides) */
    uint32_t bad = 0;
    p = w;
    for (uint32_t i = 0; i < nb; i++) {
        const uint32_t *q = p;
        while (!(q[0] & 0x7F000000u)) q++;
        const uint32_t k = nm_parse(q, e, &B[i]);
        B[i].off = (uint16_t)(q - w); B[i].lead = (uint8_t)(q - p);
        rmax = nm_centre((const float *)(q + 12), B[i].n, c, rmax);
        for (int j = 0; j < 3; j++) {
            bad |= !nm_fin(c[j]);
            if (!i || c[j] < lo[j]) lo[j] = c[j];
            if (!i || c[j] > hi[j]) hi[j] = c[j];
        }
        p = q + k;
    }
    float ext = hi[0] - lo[0];
    if (hi[1] - lo[1] > ext) ext = hi[1] - lo[1];
    if (hi[2] - lo[2] > ext) ext = hi[2] - lo[2];
    float mag = ext;                                       /* the largest coordinate magnitude a decoded centre can have */
    for (int j = 0; j < 3; j++) { const float a = __builtin_fabsf(lo[j]) + ext; if (a > mag) mag = a; }
    /* one grid unit: the centres' box in 65535 steps, and coarse enough for the radii (<= half a box's side sum) */
    float scale = (ext > rmax ? ext : rmax) * (1.0f / 65535.0f) * 1.0001f;
    if (!(scale > 1.0e-20f)) scale = 1.0e-20f;
    bad |= !nm_fin(ext) || !nm_fin(mag) || !nm_fin(rmax);
    if (!bad) { m->org[0] = lo[0]; m->org[1] = lo[1]; m->org[2] = lo[2]; m->org[3] = scale; }
    /* pass 3: centre on the grid, radius from the decoded centre (so the grid error is inside the radius) */
    for (uint32_t i = 0; i < nb; i++) {
        nm_pk_t *const b = &B[i];
        b->q[0] = b->q[1] = b->q[2] = 0; b->r = 65535;
        if (bad) continue;
        const float *P = (const float *)(w + b->off + 12);
        nm_centre(P, b->n, c, 0.0f);
        float d[3], d2 = 0.0f;
        uint32_t nf = 0;
        for (int j = 0; j < 3; j++) {
            const float f = (c[j] - lo[j]) / scale + 0.5f;
            const uint32_t qv = f >= 65535.0f ? 65535u : f > 0.0f ? (uint32_t)f : 0u;
            b->q[j] = (uint16_t)qv; d[j] = nm_dec(m, qv, j);
        }
        for (uint32_t v = 0; v < b->n; v++) {
            const float dx = P[3 * v] - d[0], dy = P[3 * v + 1] - d[1], dz = P[3 * v + 2] - d[2], dd = dx * dx + dy * dy + dz * dz;
            nf |= !nm_fin(P[3 * v]) || !nm_fin(P[3 * v + 1]) || !nm_fin(P[3 * v + 2]);
            if (dd > d2) d2 = dd;
        }
        /* rounded up; + the decode's own rounding in another FP mode (mag * 2^-18); in grid units + 2 */
        const float rad = __builtin_sqrtf(d2) * 1.0001f + mag * 0x1p-18f;
        const float rq = rad / scale;
        if (!nf && nm_fin(rad) && rq < 65000.0f) b->r = (uint16_t)((uint32_t)rq + 2u);
    }
    nm_used += nb; nm_live += nb;
    return 1;
}

/* a key hit: the size, the table hook and the signature (a leaf lookup on the miss path: most VIF1 packets) */
static __attribute__((noinline)) const dc_nnmesh_t *nm_hit(struct dc_nnmesh *const m, const uint32_t *w, uint32_t nwords) {
    if (m->nwords != nwords || !m->nb || !dc_sd_table) { dc_nnmesh_stats.miss++; return 0; }
    if (m->sig != dc_nnmesh_sig(w, nwords)) { dc_nnmesh_stats.stale++; nm_free(m); return 0; }
    m->stamp = nm_tick;
    dc_nnmesh_stats.hit++;
    return m;
}
const dc_nnmesh_t *dc_nnmesh_lookup(const uint32_t *w, uint32_t nwords) {
    const uint32_t h = nm_fh(w);
    if (__builtin_expect(!((nm_flt[h >> 5] >> (h & 31u)) & 1u), 1)) { dc_nnmesh_stats.miss++; return 0; }
    const uint32_t sb = nm_set(w) * NM_WAYS, f = nm_probe(sb, w);
    if (__builtin_expect(!f, 1)) { dc_nnmesh_stats.miss++; return 0; }
    return nm_hit(&nm_tab[sb + nm_way(f)], w, nwords);
}

void dc_nnmesh_drop(const void *lo, const void *hi) {
    const uintptr_t a = (uintptr_t)lo, b = (uintptr_t)hi;
    if (b <= a) return;
    if (b - a >= (512u << 16)) {                           /* everything (the page filter wraps at 32 MiB) */
        for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) if (nm_key[i]) { nm_free(&nm_tab[i]); dc_nnmesh_stats.freed++; }
        memset(nm_pages, 0, sizeof nm_pages); memset(nm_ref, 0, sizeof nm_ref); memset(nm_flt, 0, sizeof nm_flt); nm_used = nm_live = 0;
        return;
    }
    uint32_t any = 0;
    for (uintptr_t pg = a >> 16, pe = (b - 1) >> 16; pg <= pe; pg++) any |= nm_pages[(pg >> 5) & 15] >> (pg & 31) & 1u;
    if (!any) return;
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
        struct dc_nnmesh *m = &nm_tab[i];
        const uint32_t *const w = nm_key[i];
        if (w && (uintptr_t)w < b && (uintptr_t)(w + m->nwords) > a) { nm_free(m); dc_nnmesh_stats.freed++; }
    }
    for (uint32_t i = 0; i < NM_REF; i++) if ((uintptr_t)nm_ref[i].w >= a && (uintptr_t)nm_ref[i].w < b) nm_ref[i].w = 0;
}
void dc_nnmesh_freed(uint32_t lo, uint32_t hi) { dc_nnmesh_drop((const void *)(uintptr_t)lo, (const void *)(uintptr_t)hi); }

uint32_t dc_nnmesh_run(const dc_nnmesh_t *m, const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes,
                       unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    dc_nnmesh_stats.batches += m->nb;
    return dc_sd_table(w, nwords, &nm_pool[m->first], m->nb, m->org, vifcnt, ubytes, mbytes, cl, wl);
}

/* ---- game: the draw leaves that REF a mesh packet (ld --wrap; weak: inert without the GAME_WRAPS line) ----
 * func_00523060 (vertex list entry) and func_0052CF60 (entry, ...) end in func_00537220 (packet, qwc, 1) for the
 * entry's vertex list {flags, qwc, packet, ...} at entry + 4. Registering reads game memory only. */
#define NM_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
static inline int nm_ptr(uint32_t a) { return a >= 0x00100000u && a < 0x02000000u && !(a & 3u); }
static void nm_leaf(uint32_t ent) {
    if (!dc_sd_table || !nm_ptr(ent)) return;
    const uint32_t d = NM_W(ent + 4);
    if (!nm_ptr(d)) return;
    const uint32_t qwc = NM_W(d + 4), pk = NM_W(d + 8);
    if (!nm_ptr(pk) || (pk & 15u) || !qwc || qwc > 0x3FFFu) return;
    dc_nnmesh_register((const uint32_t *)(uintptr_t)pk, qwc * 4u);
}
uint32_t __real_func_00523060(uint32_t a0) __attribute__((weak));
uint32_t __wrap_func_00523060(uint32_t a0) { nm_leaf(a0); return __real_func_00523060(a0); }
uint32_t __real_func_0052CF60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) __attribute__((weak));
uint32_t __wrap_func_0052CF60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { nm_leaf(a0); return __real_func_0052CF60(a0, a1, a2, a3); }

extern uint32_t dc_sd_try_calls __attribute__((weak));   /* dc_vu1.c: stream-direct match attempts of the VIF1 loop (stat builds) */
void dc_nnmesh_report(void) {
    const dc_nnmesh_stats_t *s = &dc_nnmesh_stats;
    uint32_t live = 0, rp = 0, rb = 0;
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) live += nm_key[i] != 0;
    for (uint32_t i = 0; i < NM_REF; i++) if (nm_ref[i].w && nm_ref[i].nb) { rp++; rb += nm_ref[i].nb; }
    printf("nnmesh: refused set now %lu packets / %lu batches, %lu registrations refused without a parse; sd_try calls %lu\n",
           (unsigned long)rp, (unsigned long)rb, (unsigned long)s->defer, (unsigned long)(&dc_sd_try_calls ? dc_sd_try_calls : 0));
    printf("nnmesh: registered %lu (parsed %lu, refused %lu, evicted %lu, freed %lu, compactions %lu; %lu packets, %lu / %u "
           "batch entries); packets hit %lu (%lu table batches) miss %lu stale %lu\n",
           (unsigned long)s->reg, (unsigned long)s->parsed, (unsigned long)s->full, (unsigned long)s->evict,
           (unsigned long)s->freed, (unsigned long)s->compact, (unsigned long)live, (unsigned long)nm_live, (unsigned)NM_POOL,
           (unsigned long)s->hit, (unsigned long)s->batches, (unsigned long)s->miss, (unsigned long)s->stale);
}
