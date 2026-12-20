/* NN mesh packet registry and runner: see dc_nnmesh.h. Plain C (host tests: tests/vu1/sd.mk nntest).
 *
 * 32 KiB in all: 128 packet entries (16 sets x 8 ways on the packet address, 32 bytes) and a pool of 1,792 packed
 * batch entries (16 bytes: the static match + a quantised sphere). No game memory is written.
 * Lifetime of an entry:
 *   1. freed (hook D, dc_nnmesh_freed): a game heap free or layout switch that touches the packet drops it. A page
 *      filter (one bit per 64 KiB page holding a registered packet) keeps the other frees at one test.
 *   2. signature (second guard): 32 words sampled across the packet (codes and vertex data) + its size, checked at
 *      every registration (draw) and lookup (chain run).
 *   3. LRU: a new packet takes a free way, else the oldest way of its set, and pool room from the least recently used
 *      packets (the pool is compacted first). A packet used within the last NM_HOT registrations is never a victim:
 *      when only such packets are left the new one is refused (it runs through dc_vu1_vif1_run as before) and not
 *      parsed again for NM_HOT registrations, so a working set larger than the pool does not thrash.
 * Parse (once per packet) = dc_vu1.c sd_match_c on every batch, with what depends on the VIF state left to
 * dc_sd_batch: the four UNPACKs must address TOP + 0 / 2 / 3 / 4 all relatively (0x8000 | k) or all absolutely with
 * one TOP (kept: dc_sd_batch compares it with TOPS); TOP's range / cached constants and the write mask are checked
 * at run time. The table stops at the first thing that is not such a batch; the rest of the packet runs through
 * dc_vu1_vif1_run. A packet without a leading batch takes no entry (remembered among the refused ones).
 * Sphere per batch: centre = the box centre of its positions on a 16-bit grid over the packet's box of centres, radius
 * = the largest distance from the DECODED centre, rounded up to the grid (65535: unknown / not finite -> Inf).
 * Without hook B (dc_sd_batch not linked) nothing is registered and lookups miss. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "dc_nnmesh.h"
#include "dc_sd.h"

#ifndef NM_SETS
#define NM_SETS 16u                      /* tests override the sizes (a registry that holds a whole corpus) */
#endif
#define NM_WAYS 8u
#ifndef NM_POOL
#define NM_POOL 1792u
#endif
#define NM_HOT  512u                     /* registrations (about two Dragon Road frames of mesh draws) */
#define NM_REF  16u                      /* refused packets remembered */

struct dc_nnmesh {
    const uint32_t *w;                   /* the packet; NULL = free */
    uint32_t sig;
    uint16_t nwords, nb, first, stamp;   /* batches (0: none memoisable), first pool index, last use (nm_tick) */
    float org[3], scale;                 /* the sphere grid: centre = org + q * scale, radius = r * scale */
};
typedef struct { uint16_t off; uint8_t n, fmt, nz, lead; uint16_t top, q[3], r; } nm_pk_t;
typedef char nm_sizes[sizeof(nm_pk_t) == 16 && (sizeof(void *) != 4 || sizeof(struct dc_nnmesh) == 32) && NM_POOL <= 65535u ? 1 : -1];
static struct dc_nnmesh nm_tab[NM_SETS * NM_WAYS];
static nm_pk_t nm_pool[NM_POOL];
static uint32_t nm_used, nm_live;        /* pool: end of the used part, entries owned by live packets */
static uint16_t nm_tick;
static uint32_t nm_pages[16];            /* page filter: bit ((addr >> 16) & 511) */
static struct { const uint32_t *w; uint16_t tick, on; } nm_ref[NM_REF];
dc_nnmesh_stats_t dc_nnmesh_stats;

static inline uint32_t nm_set(const uint32_t *w) { return ((uint32_t)(((uintptr_t)w >> 4) * 2654435761u) >> 20) & (NM_SETS - 1u); }
static inline uint32_t nm_age(const struct dc_nnmesh *m) { return (uint16_t)(nm_tick - m->stamp); }
static inline void nm_page_set(const uint32_t *w, uint32_t nwords) {
    for (uintptr_t a = (uintptr_t)w >> 16, e = ((uintptr_t)(w + nwords) - 1) >> 16; a <= e; a++) nm_pages[(a >> 5) & 15] |= 1u << (a & 31);
}

uint32_t dc_nnmesh_sig(const uint32_t *w, uint32_t nwords) {
    uint32_t h = nwords * 2246822519u, i = 0;
    const uint32_t step = nwords / 32u ? nwords / 32u : 1u;
    for (uint32_t k = 0; k < 32u && i < nwords; k++, i += step) h = (h ^ w[i]) * 16777619u;
    return h ^ w[nwords - 1];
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
static inline float nm_dec(const struct dc_nnmesh *m, uint32_t q, int j) { return m->org[j] + (float)q * m->scale; }

/* pool compaction: the live packets' blocks slide down in pool order */
static void nm_compact(void) {
    uint32_t to = 0;
    dc_nnmesh_stats.compact++;
    for (;;) {
        struct dc_nnmesh *best = 0;
        for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
            struct dc_nnmesh *m = &nm_tab[i];
            if (m->w && m->nb && m->first >= to && (!best || m->first < best->first)) best = m;
        }
        if (!best) break;
        if (best->first != to) { memmove(&nm_pool[to], &nm_pool[best->first], best->nb * sizeof(nm_pk_t)); best->first = (uint16_t)to; }
        to += best->nb;
    }
    nm_used = nm_live = to;
}
static void nm_free(struct dc_nnmesh *m) { nm_live -= m->nb; m->w = 0; m->nb = 0; }
/* room for nb pool entries: compaction, then the least recently used packets (never one used within NM_HOT) */
static int nm_room(uint32_t nb) {
    if (nb > NM_POOL) return 0;
    if (nm_used + nb <= NM_POOL) return 1;
    for (;;) {
        if (nm_live + nb <= NM_POOL) { nm_compact(); return 1; }
        struct dc_nnmesh *v = 0;
        for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
            struct dc_nnmesh *m = &nm_tab[i];
            if (m->w && m->nb && nm_age(m) > NM_HOT && (!v || nm_age(m) > nm_age(v))) v = m;
        }
        if (!v) return 0;
        nm_free(v); dc_nnmesh_stats.evict++;
    }
}

int dc_nnmesh_register(const uint32_t *w, uint32_t nwords) {
    dc_nnmesh_stats.reg++;
    if (!w || ((uintptr_t)w & 3) || nwords < 17 || nwords > 0xFFFFu) return 0;
    nm_tick++;
    struct dc_nnmesh *const s = &nm_tab[nm_set(w) * NM_WAYS];
    const uint32_t sig = dc_nnmesh_sig(w, nwords);
    struct dc_nnmesh *m = 0;
    for (uint32_t i = 0; i < NM_WAYS; i++) if (s[i].w == w) m = &s[i];
    if (m) {
        if (m->nwords == nwords && m->sig == sig) { m->stamp = nm_tick; return m->nb != 0; }
        nm_free(m);                                        /* other content at this address */
    }
    const uint32_t ri = (uint32_t)((uintptr_t)w >> 4) & (NM_REF - 1u);
    if (nm_ref[ri].on && nm_ref[ri].w == w && (uint16_t)(nm_tick - nm_ref[ri].tick) <= NM_HOT) return 0;
    nm_ref[ri].on = 0;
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
        for (uint32_t i = 0; i < NM_WAYS; i++) if (!s[i].w) { m = &s[i]; break; }
        if (!m) {
            m = &s[0];
            for (uint32_t i = 1; i < NM_WAYS; i++) if (nm_age(&s[i]) > nm_age(m)) m = &s[i];
            if (nm_age(m) <= NM_HOT) m = 0; else { nm_free(m); dc_nnmesh_stats.evict++; }
        }
    }
    if (!nb || !m || !nm_room(nb)) {                       /* no batch, or no room: not looked at again for NM_HOT */
        if (nb) dc_nnmesh_stats.full++;
        nm_ref[ri].w = w; nm_ref[ri].tick = nm_tick; nm_ref[ri].on = 1;
        return 0;
    }
    dc_nnmesh_stats.parsed++;
    m->w = w; m->sig = sig; m->nwords = (uint16_t)nwords; m->nb = (uint16_t)nb; m->first = (uint16_t)nm_used; m->stamp = nm_tick;
    m->org[0] = m->org[1] = m->org[2] = 0.0f; m->scale = 1.0f;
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
    if (!bad) { m->org[0] = lo[0]; m->org[1] = lo[1]; m->org[2] = lo[2]; m->scale = scale; }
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

const dc_nnmesh_t *dc_nnmesh_lookup(const uint32_t *w, uint32_t nwords) {
    struct dc_nnmesh *m = &nm_tab[nm_set(w) * NM_WAYS], *const me = m + NM_WAYS;
    while (m < me && m->w != w) m++;
    if (m == me || m->nwords != nwords || !m->nb || !dc_sd_batch) { dc_nnmesh_stats.miss++; return 0; }
    if (m->sig != dc_nnmesh_sig(w, nwords)) { dc_nnmesh_stats.stale++; nm_free(m); return 0; }
    m->stamp = nm_tick;
    dc_nnmesh_stats.hit++;
    return m;
}

void dc_nnmesh_drop(const void *lo, const void *hi) {
    const uintptr_t a = (uintptr_t)lo, b = (uintptr_t)hi;
    if (b <= a) return;
    if (b - a >= (512u << 16)) {                           /* everything (the page filter wraps at 32 MiB) */
        for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) if (nm_tab[i].w) { nm_free(&nm_tab[i]); dc_nnmesh_stats.freed++; }
        memset(nm_pages, 0, sizeof nm_pages); memset(nm_ref, 0, sizeof nm_ref); nm_used = nm_live = 0;
        return;
    }
    uint32_t any = 0;
    for (uintptr_t pg = a >> 16, pe = (b - 1) >> 16; pg <= pe; pg++) any |= nm_pages[(pg >> 5) & 15] >> (pg & 31) & 1u;
    if (!any) return;
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) {
        struct dc_nnmesh *m = &nm_tab[i];
        if (m->w && (uintptr_t)m->w < b && (uintptr_t)(m->w + m->nwords) > a) { nm_free(m); dc_nnmesh_stats.freed++; }
    }
    for (uint32_t i = 0; i < NM_REF; i++) if ((uintptr_t)nm_ref[i].w >= a && (uintptr_t)nm_ref[i].w < b) nm_ref[i].on = 0;
}
void dc_nnmesh_freed(uint32_t lo, uint32_t hi) { dc_nnmesh_drop((const void *)(uintptr_t)lo, (const void *)(uintptr_t)hi); }

uint32_t dc_nnmesh_run(const dc_nnmesh_t *m, const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes,
                       unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    const uint32_t *const e = w + nwords, *p = w;
    const nm_pk_t *k = &nm_pool[m->first];
    dc_nnmesh_batch_t b;
    for (uint32_t i = m->nb; i; i--, k++) {
        const uint32_t n = k->n, fmt = k->fmt & 0x7Fu;
        b.off = k->off; b.n = (uint8_t)n; b.fmt = k->fmt; b.nz = k->nz; b.lead = k->lead; b.top = k->top;
        b.col = (uint16_t)(13 + 3 * n);
        b.uv = (uint16_t)(b.col + nm_colw(n, fmt) + 1);
        const uint32_t qe = b.uv + nm_uvw(n, fmt);
        b.pw = (uint16_t)(qe - 6); b.k = (uint16_t)(qe + k->nz + 1);
        b.bound[0] = nm_dec(m, k->q[0], 0); b.bound[1] = nm_dec(m, k->q[1], 1); b.bound[2] = nm_dec(m, k->q[2], 2);
        b.bound[3] = k->r == 65535 ? __builtin_inff() : (float)k->r * m->scale;
        const uint32_t *const q = w + b.off;
        dc_nnmesh_stats.batches++;
        const uint32_t r = dc_sd_batch(q, e, &b, vifcnt, ubytes, cl, wl);
        if (r == b.k) { vifcnt[0x00] += b.lead; p = q + r; dc_nnmesh_stats.taken++; continue; }
        /* not taken: this batch's codes one by one, then the next batch from the table again */
        const uint32_t *s = p;
        if (r) { vifcnt[0x00] += b.lead; s = q + 1; dc_nnmesh_stats.declined++; } else dc_nnmesh_stats.pre++;
        const uint32_t *const be = q + b.k;
        p = s + dc_vu1_vif1_run(s, (uint32_t)(be - s), vifcnt, ubytes, mbytes, cl, wl);
        if (p != be) return (uint32_t)(p - w);             /* stopped inside: the walker's stream path takes over */
    }
    if (p < e) {
        dc_nnmesh_stats.tail_words += (uint32_t)(e - p);
        p += dc_vu1_vif1_run(p, (uint32_t)(e - p), vifcnt, ubytes, mbytes, cl, wl);
    }
    return (uint32_t)(p - w);
}

/* ---- game: the draw leaves that REF a mesh packet (ld --wrap; weak: inert without the GAME_WRAPS line) ----
 * func_00523060 (vertex list entry) and func_0052CF60 (entry, ...) end in func_00537220 (packet, qwc, 1) for the
 * entry's vertex list {flags, qwc, packet, ...} at entry + 4. Registering reads game memory only. */
#define NM_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
static inline int nm_ptr(uint32_t a) { return a >= 0x00100000u && a < 0x02000000u && !(a & 3u); }
static void nm_leaf(uint32_t ent) {
    if (!dc_sd_batch || !nm_ptr(ent)) return;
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

void dc_nnmesh_report(void) {
    const dc_nnmesh_stats_t *s = &dc_nnmesh_stats;
    uint32_t live = 0;
    for (uint32_t i = 0; i < NM_SETS * NM_WAYS; i++) live += nm_tab[i].w != 0;
    printf("nnmesh: registered %lu (parsed %lu, refused %lu, evicted %lu, freed %lu, compactions %lu; %lu packets, %lu / %u "
           "batch entries); packets hit %lu miss %lu stale %lu; batches %lu: taken %lu, handler declined %lu, not attempted "
           "%lu; %lu words left to the VIF1 loop\n",
           (unsigned long)s->reg, (unsigned long)s->parsed, (unsigned long)s->full, (unsigned long)s->evict,
           (unsigned long)s->freed, (unsigned long)s->compact, (unsigned long)live, (unsigned long)nm_live, (unsigned)NM_POOL,
           (unsigned long)s->hit, (unsigned long)s->miss, (unsigned long)s->stale, (unsigned long)s->batches,
           (unsigned long)s->taken, (unsigned long)s->declined, (unsigned long)s->pre, (unsigned long)s->tail_words);
}
