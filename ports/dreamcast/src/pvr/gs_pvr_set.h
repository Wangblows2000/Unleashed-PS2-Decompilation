/* gs_pvr_set.h: upload sets of src/pvr/gs_pvr.c (included there; the packets that name them: gs_pvr_run.h).
 * A set = the native-leaf uploads one upload packet of the game made: one texture asset (CLUT, level 0, mip levels) at one
 * GS address.  The game cycles its textures through a few GS addresses, so the same packets come back several times per
 * frame and each one overwrites the uploads of the one before (b196p Dragon Road: ~570 uploads a frame, under 1 % of them over
 * themselves).  An overwritten upload that belongs to a set falls asleep instead of being released: it leaves us[] and with
 * that every lookup, but its slot, records, CLUT copy, VRAM and views stay as they are; when its packet comes again
 * (gs_pvr_run.h) it is put back.  So a texture swap changes us[] and two bits per upload, nothing else (rs_wake).
 * Lifetime: rs_age (as long as all sleepers weigh little), or VRAM / a slot / the same record elsewhere is needed,
 * and the set ends (rs_free): its sleeping uploads are freed or parked (their views freed, or ghosts of the parked copy), its
 * live ones are ordinary uploads again. */
#include <stddef.h>
typedef struct {   /* first line: all a known packet and a draw ask; second: the stub, and what compares or makes a packet */
    uint32_t uid;                              /* this making of the set, the mark in the packets that name it (gs_pvr_run.h): entry number | count << 8, never 0; ended: 0 */
    uint32_t ser;                              /* dc_dma_chain_serial when the stub was last read and found in place */
    uint32_t stub;                             /* the asset's stub: address, = the source of the first transfer */
    uint32_t bb0;                              /* BITBLTBUF high word of the first transfer */
    uint16_t slot[RS_T], lo, hi;               /* the transfers' uploads; all their blocks lie in [lo, hi) */
    uint16_t mv;                               /* 1 + the place of the view last drawn with (tex_view), 0: none */
    uint8_t n, nz, sn, xpos, nrec, nx;         /* transfers (0: free entry), asleep (PD_BIT: see pd); sn: see rs_sv; xpos: transfers that write
                                                * TRXPOS (bits); ictx.nrec after the packet; nx: see sh */
    uint32_t check, span; int32_t blk;         /* the stub's contents */
    uint32_t rr[RS_T];                         /* TRXREG: RRW | RRH << 16 */
    uint32_t bb1, src1;                        /* second transfer: BITBLTBUF high word, source */
    uint16_t nl[RS_T];                         /* quadwords */
} __attribute__((aligned(32))) rset_t;
#define RS_BB(S, k) (*((k) ? &(S)->bb1 : &(S)->bb0))
#define RS_SRC(S, k) ((k) ? (S)->src1 : (S)->stub)
_Static_assert(sizeof(rset_t) == 64, "rset_t: two cache lines");
_Static_assert(offsetof(rset_t, check) == 32 && RS_T == 2, "rset_t: first line");
static rset_t rs[RS_N];
static uint32_t rs_used[(RS_N + 31) / 32];      /* bit: rs[].n (run_learn: the first free entry; rs_age) */
static uint32_t rs_sv[RS_N];                    /* rs[].sn: the page of the set's stub was out when the stub was last read (dc_vm_snap_set), this its snapshot's number */
static uint32_t rs_mix[(RS_N + 31) / 32];       /* bit: a transfer sent on its own found its content in a member of the set and left it there: that member may be another packet's too (rs_idle) */
static uint16_t rs_wt[RS_N];                    /* what the set holds asleep: VRAM + 8 x its CLUT copies' bytes (main RAM is dearer), 32-byte units (run_learn) */
static uint8_t rs_next[RS_N];                   /* ictx.next after the packet (rl_put) */
static uint8_t rs_tick[RS_N];                   /* park_tick of the set's newest sleeper; close together, for rs_age and rs_evict ask all sets */
static uint8_t uvh[(UPL_MAX + 3) & ~3u] __attribute__((aligned(4)));   /* by slot: VFP_H of the texture data its upload got last (inl_attach; not cleared: ask the upload) */
#define VFP_H(fp) ((uint8_t)((fp) ^ (fp) >> 8 ^ (fp) >> 16 ^ (fp) >> 24))
#define SH_H(a) (((a) >> 5 ^ (a) >> 10 ^ (a) >> 16) & 255)
static uint8_t sh[256];                         /* sets by the source of their first transfer: 1 + the first, then rset_t.nx */
/* packets / transfers taken from a set, uploads woken; sets made, ended, ended for another upload of a record; upload packets
 * learned, of a form not known; uploads asleep now, at most; sets moved to another address; packets known by their mark,
 * compared all the same, different (0); views found by their set's note (tex_view); sets given to the
 * other copy of their asset; packets put off, pd_sync runs */
static struct { uint32_t run, xfer, wake, made, lost, steal, no, other, nz, nz_peak, move, known, kcmp, kbad, tv, twin, put, sync, kt /* builds taken from kt[] (gs_pvr.c) */; } rc_s;
#ifdef GS_PVR_RUN_CHECK   /* the upload table without sets (gs_pvr_runchk.h) */
static struct { uint32_t b0, b1, hhi, hlo; } cm[UPL_MAX];
static int ncm;
static void cm_put(uint32_t b0, uint32_t b1, uint32_t hhi, uint32_t hlo) {
    int n = 0, at;
    for (int k = 0; k < ncm; k++) if (!(cm[k].b0 < b1 && b0 < cm[k].b1)) cm[n++] = cm[k];
    for (at = n; at > 0 && cm[at - 1].b0 > b0; at--) if (at < UPL_MAX) cm[at] = cm[at - 1];
    cm[at].b0 = b0; cm[at].b1 = b1; cm[at].hhi = hhi; cm[at].hlo = hlo; ncm = n + 1;
}
static void cm_id(uint32_t b0, uint64_t id) { for (int k = 0; k < ncm; k++) if (cm[k].b0 == b0) { cm[k].hhi = (uint32_t)(id >> 32); cm[k].hlo = (uint32_t)id; } }
static void cm_cut(uint32_t b0, uint32_t b1) { int n = 0; for (int k = 0; k < ncm; k++) if (!(cm[k].b0 >= b0 && cm[k].b0 < b1)) cm[n++] = cm[k]; ncm = n; }
#define CM(x) x
#else
#define CM(x) ((void)0)
#endif
/* the last upload packet taken whole: what it left in the transfer registers, not in place yet (rl_put, gs_pvr_run.h) */
static struct { const rset_t *set; uint8_t xpos; } rl PVR_HOT = { NULL, 0 };   /* xpos: a packet since rl_put wrote TRXPOS (0) */
static void rl_put(void);
static inline void rl_sync(void) { if (__builtin_expect(rl.set != NULL, 0)) rl_put(); }
static inline int upl_asleep(int i) { return ub[i].st == US_ASLEEP; }
#ifndef DC_NOSTATS
static void sleep_stat(int i) {
    if (++rc_s.nz > rc_s.nz_peak) rc_s.nz_peak = rc_s.nz;
    if (ub[i].hv && upl[i].vram) { gs_pvr_tex_stats.inl_vram -= upl[i].vbytes; gs_pvr_tex_stats.inl_park += upl[i].vbytes; }
}
#endif
static void upl_sleep(int i) {   /* a live set member overwritten (the caller keeps us[] with us_keep, as for upl_release) */
    rset_t *S1 = &rs[ub[i].set - 1u];
    ub[i].st = US_ASLEEP;
    us_del(i);
    S1->nz++; rs_tick[S1 - rs] = (uint8_t)park_tick;
    DC_STAT(sleep_stat(i));
}
static inline void upl_wake(int i) {   /* back at its GS address: put into us[] by the caller, which makes it US_LIVE */
    (void)i;
    DC_STAT(rc_s.nz--; rc_s.wake++;
            if (ub[i].hv && upl[i].vram) {
                gs_pvr_tex_stats.inl_park -= upl[i].vbytes; gs_pvr_tex_stats.inl_vram += upl[i].vbytes;
                gs_pvr_tex_stats.inl_reuse++; gs_pvr_tex_stats.inl_reuse_bytes += upl[i].vbytes; uc.swap++;
            });
}
/* the uploads uo[0..n) make room: us[] is the caller's */
static void upl_leave(int n) {
    us_keep = 1;
    for (int j = 0; j < n; j++) if (ub[uo[j]].set) upl_sleep(uo[j]); else upl_release(uo[j]);
    us_keep = 0;
}
/* the uploads s[] of S1, one by one: part of it is live, or an upload lies between its two */
static __attribute__((noinline)) void rs_wake_each(const uint16_t *s, int n) {
    for (int k = 0; k < n; k++) {
        const int i = s[k];
        if (!upl_asleep(i)) continue;
        const int kl = us_lt(ub[i].b1), no = us_overlap_k(kl, ub[i].b0, uo);
        upl_leave(no);
        us_run_replace(kl - no, no, uo, i);
        upl_wake(i);
    }
}
/* The uploads of S1 that are asleep go back to their addresses, over what lies there. A set asleep as a whole over nothing but
 * set members (nearly every packet) goes in one step: they fall asleep (upl_sleep), it wakes (upl_wake) in their place in us[]
 * (us_run_put), written out here so that a packet runs through one short piece of code. */
static __attribute__((noinline)) void rs_wake_slow(rset_t *S1) {
    const int a = S1->n == 2 && ub[S1->slot[1]].b0 < ub[S1->slot[0]].b0;
    const uint16_t s[RS_T] = { S1->slot[a], S1->slot[S1->n - 1 - a] };
    rs_wake_each(s, S1->n);
    S1->nz = 0;
}
static __attribute__((noinline)) void rs_wake_gen(rset_t *S1) {
    _Static_assert(RS_T == 2, "rs_wake_gen: two uploads at most");
    const uint32_t n = S1->n;
    if (S1->nz != n) { rs_wake_slow(S1); return; }
    uint32_t s0 = S1->slot[0], s1 = S1->slot[n - 1];     /* by address; n = 1: the same */
    if (ub[s1].b0 < ub[s0].b0) { const uint32_t x = s0; s0 = s1; s1 = x; }
    const uint32_t b0 = ub[s0].b0, m0 = ub[s0].b1, m1 = ub[s1].b0, e = ub[s1].b1;
    const uint32_t k0 = (uint32_t)us_from(b0);
    uint32_t k = k0;
    for (; k < (uint32_t)nus && ub[us[k]].b0 < e; k++) {
        const uint32_t i = us[k];
        if (!ub[i].set || (ub[i].b0 >= m0 && ub[i].b1 <= m1)) { rs_wake_slow(S1); return; }   /* released, or between the two: it stays */
    }
    for (uint32_t j = k0; j < k; j++) {
        const uint32_t i = us[j];
        rset_t *L = &rs[ub[i].set - 1u];
        ub[i].st = US_ASLEEP;
        L->nz++; rs_tick[L - rs] = (uint8_t)park_tick;
        DC_STAT(sleep_stat((int)i));
    }
    if (k - k0 != n) us_shift((int)k, (int)(n - (k - k0)));
    us_gen++;
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t i = j ? s1 : s0;
        us[k0 + j] = (uint16_t)i; ub[i].st = US_LIVE;
        ubh[DBH(j ? m1 : b0)].slot = (uint16_t)(i + 1);
        upl_wake((int)i);
    }
    S1->nz = 0;
}
/* The same for nearly every packet: a CLUT and its texture, both asleep, over uploads of sets.  Which of the two lies lower differs from
 * model to model (c22, 0x43 by day: the second one in all 207 packets an update); what leaves begins where the last search for that base ended (ubh.pos), and an upload that starts at the base itself needs no look at the one before
 * it; one that reaches past the woken ones ends the run without a look at the next.  Anything else: rs_wake_gen. */
typedef uint32_t __attribute__((may_alias)) ub_w;
#define UB_R(i) (*(const ub_w *)&ub[i])         /* an upload's block range: b0 | b1 << 16 */
static __attribute__((noinline)) void rs_wake(rset_t *S1) {
    _Static_assert(sizeof(ub_t) == 8, "UB_R");
    if (__builtin_expect(S1->n != 2 || S1->nz != 2, 0)) { rs_wake_gen(S1); return; }
    uint32_t s0 = S1->slot[0], s1 = S1->slot[1], r0 = UB_R(s0), r1 = UB_R(s1);
    if ((r1 & 0xFFFF) < (r0 & 0xFFFF)) { uint32_t x = s0; s0 = s1; s1 = x; x = r0; r0 = r1; r1 = x; }   /* by address */
    const uint32_t b0 = r0 & 0xFFFF, m1 = r1 & 0xFFFF, m0 = r0 >> 16, e = r1 >> 16;
    __typeof__(&ubh[0]) const h = &ubh[DBH(b0)];
    uint16_t *p = &us[h->pos], *const pe = &us[nus];
    if (__builtin_expect(p >= pe || (UB_R(*p) & 0xFFFF) != b0, 0)) p = &us[us_from(b0)];
    uint16_t *q = p;
    while (q != pe) {
        const uint32_t i = *q, r = UB_R(i), x = r & 0xFFFF, y = r >> 16;
        if (x >= e) break;
        if (__builtin_expect(!ub[i].set || (y <= m1 && x >= m0), 0)) goto gen;   /* released, or between the two: it stays */
        q++;
        if (y >= e) break;
    }
    if (q != p) {
        const uint16_t *j = p;
        do {
            ub_t *const U = &ub[*j];
            rset_t *const L = &rs[U->set - 1u];
            U->st = US_ASLEEP;
            L->nz++; rs_tick[L - rs] = (uint8_t)park_tick;
            DC_STAT(sleep_stat(*j));
        } while (++j != q);
    }
    if (q != p + 2) us_shift((int)(q - us), 2 - (int)(q - p));
    us_gen++;
    p[0] = (uint16_t)s0; ub[s0].st = US_LIVE; h->slot = (uint16_t)(s0 + 1); upl_wake((int)s0);
    p[1] = (uint16_t)s1; ub[s1].st = US_LIVE; ubh[DBH(m1)].slot = (uint16_t)(s1 + 1); upl_wake((int)s1);
    S1->nz = 0;
    return;
gen:
    rs_wake_gen(S1);
}
/* Uploads put off.  The game sends more textures than it draws with before the next ones cover them, and nothing but a look-up can tell: a packet
 * of a known set only writes its place in GS memory and the set down here (pd), in order; us[], states and sleepers are brought to what the
 * packets made when somebody asks (pd_sync), each set once and covered ones never.  Rules:
 *  - whoever reads or changes us[], ub[].st, rset_t.nz or uploads as live calls pd_sync first: every way into them does (xfer_begin,
 *    run_new, tv_find, clut_upl, seg_ensure, tex_evict, rs_evict, rs_steal, detach, flip, report);
 *  - tex_view answers without that when no later packet touched the span of its set (pd_live), the usual case: the texture sent last;
 *  - a set written down has PD_BIT in nz: it is neither live nor asleep for anybody else, does not end before pd_sync and does not move, but by pd_off.
 * What pd_sync leaves = the packets one after the other: from the newest back, an upload is live if no newer one touches its blocks; its
 * blocks lose what lay there in any case.
 * A set whose texture a later packet has written over is asleep in the end, wherever it was: it moves (pd_off), nothing else is brought up to date.  Its older
 * entry stays: something was written there, though nothing of it is live.  (The game sends a texture to another address in 190 of 322 packets of a picture of
 * 0x4E, 83 times soon after the last one.)  So of a set's entries the newest is the set (PD_BIT), others at another place count as written only.
 * A full list first loses what later entries cover (pd_pack). */
#define PD_N 64u
#define PD_BIT 0x80u
static struct { uint16_t lo, hi, s, rsv; } pd[PD_N];   /* span of the set's uploads, its place */
typedef struct { uint16_t lo, hi; } iv_t;
static void pd_drop(uint32_t b0, uint32_t b1) {        /* nothing live in [b0, b1) */
    const int kl = us_lt(b1), no = us_overlap_k(kl, b0, uo);
    if (!no) return;
    upl_leave(no);
    us_run_drop(kl - no, no, uo);
}
/* what the entries looked at so far have written, newest first: [lo, hi) of entry n against it. 1: covered; else *hit: some of it, *at: the interval it touches (nc: none) */
static inline __attribute__((always_inline)) uint32_t pd_in(const iv_t *c, const uint32_t nc, const uint32_t lo, const uint32_t hi, uint32_t *hit, uint32_t *at) {
    *hit = 0; *at = nc;
    for (uint32_t j = 0; j < nc; j++) {
        if (lo > c[j].hi || c[j].lo > hi) continue;
        *at = j;
        *hit |= (uint32_t)(lo < c[j].hi && c[j].lo < hi);
        if (lo >= c[j].lo && hi <= c[j].hi) return 1;
    }
    return 0;
}
static inline __attribute__((always_inline)) uint32_t pd_add(iv_t *c, const uint32_t nc, const uint32_t lo, const uint32_t hi, const uint32_t at) {
    if (at == nc) { c[nc].lo = (uint16_t)lo; c[nc].hi = (uint16_t)hi; return nc + 1; }
    if (lo < c[at].lo) c[at].lo = (uint16_t)lo;
    if (hi > c[at].hi) c[at].hi = (uint16_t)hi;
    return nc;
}
static inline __attribute__((always_inline)) uint32_t rs_full(const rset_t *S1) {   /* no gap between its uploads */
    const uint32_t a = UB_R(S1->slot[0]), b = UB_R(S1->slot[S1->n - 1]);
    return S1->n == 1 || a >> 16 == (b & 0xFFFF) || b >> 16 == (a & 0xFFFF);
}
static __attribute__((noinline)) void pd_sync_run(void) {
    iv_t c[2 * PD_N];                                  /* blocks written by newer packets */
    uint8_t w[PD_N], m[PD_N];                          /* sets with live uploads, which (bits) */
    uint32_t nc = 0, nw = 0, n = pd_n, hit, at;
    pd_n = 0;
    DC_STAT(rc_s.sync++);
    while (n--) {
        const uint32_t s = pd[n].s, lo = pd[n].lo, hi = pd[n].hi;
        rset_t *const S1 = &rs[s];
        const uint32_t is = S1->nz & PD_BIT;
        if (is) { S1->nz &= (uint8_t)~PD_BIT; rs_tick[S1 - rs] = (uint8_t)park_tick; rs_mix[s / 32] &= ~(1u << s % 32); }
        else if (lo == S1->lo) continue;               /* a newer packet of the same set */
        if (pd_in(c, nc, lo, hi, &hit, &at)) continue; /* covered: as a whole first, nearly every set lies inside what newer ones wrote, or beside it */
        uint32_t live = 0;
        if (is && !hit && rs_full(S1)) { nc = pd_add(c, nc, lo, hi, at); live = (1u << S1->n) - 1; }
        else for (uint32_t k = 0; k < S1->n; k++) {
            const uint32_t b0 = ub[S1->slot[k]].b0 - S1->lo + lo, b1 = ub[S1->slot[k]].b1 - S1->lo + lo;
            if (pd_in(c, nc, b0, b1, &hit, &at)) continue;
            if (is && !hit) live |= 1u << k; else pd_drop(b0, b1);
            nc = pd_add(c, nc, b0, b1, at);
        }
        if (live) { w[nw] = (uint8_t)s; m[nw++] = (uint8_t)live; }
    }
    for (uint32_t k = 0; k < nw; k++) {
        rset_t *const S1 = &rs[w[k]];
        if (!S1->nz) continue;
        if (m[k] == (1u << S1->n) - 1) { rs_wake(S1); continue; }
        const uint16_t i = S1->slot[m[k] >> 1];      /* one of two */
        if (upl_asleep(i)) { rs_wake_each(&i, 1); S1->nz--; }
    }
    DC_STAT(if (nus > upl_peak) upl_peak = (uint16_t)nus);
}
/* set S1 is asleep as a whole, whatever of it was live: its texture was written over */
static void pd_down(rset_t *S1) {
    S1->nz &= (uint8_t)~PD_BIT; rs_tick[S1 - rs] = (uint8_t)park_tick;
    if (S1->nz != S1->n) for (uint32_t j = 0; j < S1->n; j++) if (!upl_asleep(S1->slot[j])) upl_sleep(S1->slot[j]);
}
/* set S1 is one texture, or a CLUT and its texture: when the texture is written over the CLUT is of no use, every TEX0 names a picture's own CLUT (177 of 177
 * draws of a picture of 0x4E).  (Two packets of one picture, the texture of each over the other's but not over its CLUT, made a new set each time: 12,000
 * instructions, four times a picture.) */
static uint32_t rs_pic(const rset_t *S1) { return S1->n == 1 || (upl[S1->slot[0]].r0 && upl[S1->slot[0]].r0->kind == PVTX_CLUT); }
/* (after pd_sync) free to move.  Not with a CLUT that another packet of the asset may have left where it was (rs_mix), its own texture elsewhere: that picture is still drawn with it */
static uint32_t rs_idle(const rset_t *S1) {
    const uint32_t s = (uint32_t)(S1 - rs);
    return S1->nz == S1->n || (S1->nz == 1 && upl_asleep(S1->slot[1]) && !(rs_mix[s / 32] >> s % 32 & 1) && rs_pic(S1));
}
/* set S1, not asleep as a whole, is wanted at another address: 1: it is asleep now; 0: its texture is live */
static __attribute__((noinline)) uint32_t pd_off(rset_t *S1) {
    if (!(S1->nz & PD_BIT) && rs_idle(S1)) { pd_down(S1); return 1; }   /* (written over before the list began) */
    if (pd_n) {
        const uint32_t s = (uint32_t)(S1 - rs), is = S1->nz & PD_BIT, r0 = UB_R(S1->slot[0]), r1 = UB_R(S1->slot[S1->n - 1]);
        /* what must have been written over (rs_idle): the texture (bit 1), without a CLUT of its own, or with one that another packet uses, both uploads (0x4E: 14 of 17
         * such moves an update asked pd_sync for them, and all were free) */
        uint32_t left = rs_pic(S1) && (is || S1->n == 1 || !(rs_mix[s / 32] >> s % 32 & 1)) ? 2 : 3;
        if (!is && S1->nz) left &= ~((uint32_t)upl_asleep(S1->slot[0]) | (uint32_t)upl_asleep(S1->slot[S1->n - 1]) << 1);
        for (uint32_t k = pd_n; k--; ) {
            if (pd[k].s == s) break;
            const uint32_t lo = pd[k].lo, hi = pd[k].hi, hit = (uint32_t)((r0 & 0xFFFF) < hi && lo < r0 >> 16) | (uint32_t)((r1 & 0xFFFF) < hi && lo < r1 >> 16) << 1;
            if (hit & left && rs_full(&rs[pd[k].s]) && !(left &= ~hit)) { pd_down(S1); return 1; }
        }
    }
    pd_sync_run();
    if (!rs_idle(S1)) return 0;
    pd_down(S1);
    return 1;
}
/* the list is full: without what newer entries cover; still nearly full: brought up to date */
static __attribute__((noinline)) void pd_pack(void) {
    iv_t c[2 * PD_N];
    uint32_t nc = 0, w = PD_N, hit, at, dn[(RS_N + 31) / 32];   /* dn: sets whose newest entry was seen; the entries kept move to the end */
    for (uint32_t k = 0; k < sizeof dn / sizeof *dn; k++) dn[k] = 0;
    for (uint32_t k = pd_n; k--; ) {
        const uint32_t s = pd[k].s, lo = pd[k].lo, hi = pd[k].hi, first = ~dn[s / 32] >> s % 32 & 1;
        dn[s / 32] |= 1u << s % 32;
        if (!first && lo == rs[s].lo) continue;
        if (pd_in(c, nc, lo, hi, &hit, &at)) { if (first && rs[s].nz & PD_BIT) pd_down(&rs[s]); continue; }
        pd[--w] = pd[k];
        if (rs_full(&rs[s])) nc = pd_add(c, nc, lo, hi, at);
    }
    uint32_t n = 0;
    while (w < PD_N) pd[n++] = pd[w++];
    pd_n = (__typeof__(pd_n))n;
    if (n > PD_N * 3 / 4) pd_sync_run();
}
static inline __attribute__((always_inline)) void pd_sync(void) { if (__builtin_expect(pd_n != 0, 0)) pd_sync_run(); }
/* set s, its uploads inside [lo, hi): all of them live, as things stand after the packets written down?  0: no, or not known */
static inline __attribute__((always_inline)) uint32_t pd_live(uint32_t s, uint32_t lo, uint32_t hi) {
    const uint32_t z = rs[s].nz;                       /* PD_BIT: it is written down */
    if (z && !(z & PD_BIT)) return 0;
    for (uint32_t k = pd_n; k--; ) {
        if (pd[k].s == s) return 1;
        if (lo < pd[k].hi && pd[k].lo < hi) return 0;
    }
    return 1;
}
static void rs_span(rset_t *S1) {
    const ub_t *const A = &ub[S1->slot[0]], *const B = &ub[S1->slot[S1->n - 1]];
    S1->lo = A->b0 < B->b0 ? A->b0 : B->b0; S1->hi = A->b1 > B->b1 ? A->b1 : B->b1;
}
/* the set ends. why: PF_PARK: its sleepers' textures go to the park (the record may come by another way), else freed as
 * park_free does */
static void rs_free(unsigned s, int why) {
    rset_t *S1 = &rs[s];
    const unsigned n = S1->n;
    if (rl.set == S1) rl_put();
    S1->n = 0; S1->uid = 0; rs_used[s / 32] &= ~(1u << s % 32); rc_s.lost++;
    uint8_t *h = &sh[SH_H(S1->stub)];
    while (*h != s + 1) h = &rs[*h - 1].nx;
    *h = S1->nx;
    for (unsigned k = 0; k < n; k++) ub[S1->slot[k]].set = 0;
    for (unsigned k = 0; k < n && S1->nz; k++) {
        const int i = S1->slot[k];
        if (!upl_asleep(i)) continue;
        upl_t *U = &upl[i];
        S1->nz--; DC_STAT(rc_s.nz--);
        const uint16_t vg = upl_ghosts(U, &U->vstamp);
        if (U->vram) {
            gs_pvr_tex_stats.inl_park -= U->vbytes;
            park_put(U, U->vstamp, vg);
            if (why >= 0) park_free(npark - 1, why);
        }
        if (U->cdat) { const pvtx_rec_t *C = &U->r0[U->cn >> 12]; cdat_put(U->cdat, U->cn & 0x1FF, C->hhi, C->hlo, U->cfp); }
        rc_put(U->r0, U->nr);
        ub[i].st = US_FREE; uu[i / 32] &= ~(1u << (i % 32));
        memset(U, 0, sizeof *U); ub[i].b0 = ub[i].b1 = 0; ub[i].hv = 0; ub[i].pu = 0;
    }
    S1->nz = 0;
    while (upl_hi && !ub[upl_hi - 1].b1) upl_hi--;
}
/* Every 8th flip, after the park's: sleepers of PARK_TICKS flips and more stay while all of them weigh RS_KEEP at most, the oldest go first; at 200
 * flips a set goes in any case (rs_tick has 8 bits). They went after two flips, whatever VRAM was free: a texture out of view for two pictures was
 * loaded again (Dragon Road, 5 to 14 a second), its source page read from the disc when the pager had dropped it since (172 and 274 ms, seen twice in
 * 130 s). VRAM needed: tex_evict takes them first, as before. */
#define RS_KEEP (64u << 10)
#define RS_OLD  200u
static void rs_age(void) {
    if (park_tick & 7) return;
    uint32_t sum = 0;
    uint8_t zs[RS_N]; unsigned n = 0;
    for (unsigned w = 0; w < sizeof rs_used / sizeof *rs_used; w++)
        for (uint32_t m = rs_used[w], s = w * 32; m; m >>= 1, s++)
            if (m & 1 && (uint8_t)(park_tick - rs_tick[s]) >= PARK_TICKS) {
                if (!rs[s].nz) rs_tick[s] = (uint8_t)park_tick;   /* (awake: set anew when it falls asleep) */
                else if ((uint8_t)(park_tick - rs_tick[s]) >= RS_OLD) rs_free(s, PF_AGE);
                else { zs[n++] = (uint8_t)s; sum += rs_wt[s]; }
            }
    const uint32_t keep = view_live > VIEW_MAX / 4 * 3 || rc_live > RC_MAX / 4 * 3 ? 0 : RS_KEEP / 32;   /* (tables three quarters full, peaks were 144 and 218 of 384: as before) */
    while (n && sum > keep) {
        unsigned b = 0;
        for (unsigned k = 1; k < n; k++) if ((uint8_t)(park_tick - rs_tick[zs[k]]) > (uint8_t)(park_tick - rs_tick[zs[b]])) b = k;
        sum -= rs_wt[zs[b]]; rs_free(zs[b], PF_AGE); zs[b] = zs[--n];
    }
}
/* the set with sleepers that went to sleep first ends; returns the VRAM given back (1: none, but a slot), 0: no such set */
static uint32_t rs_evict(int why) {
    pd_sync();
    int b = -1; unsigned ba = 0;
    for (unsigned s = 0; s < RS_N; s++) {
        const unsigned a = (uint8_t)(park_tick - rs_tick[s]);
        if (rs[s].n && rs[s].nz && (b < 0 || a > ba)) { b = (int)s; ba = a; }
    }
    if (b < 0) return 0;
    uint32_t got = 0;
    for (unsigned k = 0; k < rs[b].n; k++) if (upl_asleep(rs[b].slot[k])) got += upl[rs[b].slot[k]].vbytes;
    rs_free((unsigned)b, why);
    return got ? got : 1;
}
/* The slot of a new IMAGE upload over [dbp, n1), *kl = us_lt(n1): the uploads it overlaps fall asleep or are released, and it
 * takes their place in us[] (*kl = -1), or *kl is where us_add_at puts it. -1: the table is full of live uploads.
 * Host test: tests/pvr/upl_full.c. */
static int upl_take(uint32_t dbp, uint32_t n1, int *kl) {
    const int no = us_overlap_k(*kl, dbp, uo);  /* replace same base, free overlapped older uploads */
    const int k0 = *kl - no;                 /* they are the run us[k0 .. k0 + no) */
    int slot = upl_free_lo();                /* lowest slot free or freed here, as the scan took it */
    us_keep = 1;                             /* their us_del: one run replace below */
    for (int k = 0; k < no; k++)
        if (ub[uo[k]].set) upl_sleep(uo[k]); else { upl_release(uo[k]); if (slot < 0 || uo[k] < slot) slot = uo[k]; }
    us_keep = 0;
    if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;   /* lowest free slot: all from upl_hi up are free */
    if (__builtin_expect(slot < 0, 0)) {     /* sets end until there is one; the overlapped ones, all asleep, may be among them: */
        if (no) us_run_drop(k0, no, uo);     /* they leave us[] first (rs_free clears their b0, by which us_del searches) */
        *kl = k0;
        while (slot < 0 && rs_evict(PF_FULL)) {
            slot = upl_free_lo();
            if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;   /* the freed slots were the highest: rs_free lowered upl_hi */
        }
        return slot;
    }
    if (no) {
        ub[slot].b0 = (uint16_t)dbp; ub[slot].b1 = (uint16_t)(n1 < 0xFFFF ? n1 : 0xFFFF);
        us_run_replace(k0, no, uo, slot); us_repl++;
        *kl = -1;
    }
    return slot;
}
/* An upload of record R (fingerprint fp) outside its set, whose VRAM a sleeper holds: that set ends, its texture is parked.
 * Only asked when the park has none (else the data would be loaded again). */
static uint32_t rs_stolen;                      /* source of the set rs_steal ended last (run_learn, run_twin) */
static int rs_steal(const pvtx_rec_t *R, uint32_t fp) {
    pd_sync();
    /* A texture new to the stage asks this once and finds nothing: over sets and uploads (two lines each) that was 60 us. Four slots at a time by a byte of
     * the fingerprint; the set taken is the first one of rs[], as if all were asked. */
    const uint32_t h = VFP_H(fp) * 0x01010101u, *const v = (const uint32_t *)(const void *)uvh, n = ((uint32_t)upl_hi + 3) / 4;
    unsigned b = 0;
    for (uint32_t w = 0; w < n; w++) {
        const uint32_t x = v[w] ^ h;
        if (__builtin_expect(!((x - 0x01010101u) & ~x & 0x80808080u), 1)) continue;
        for (uint32_t i = 4 * w; i < 4 * w + 4 && i < UPL_MAX; i++) {
            const upl_t *const U = &upl[i];
            if (uvh[i] == (uint8_t)h && upl_asleep((int)i) && ub[i].hv && U->vram && U->vfp == fp && U->r0[U->vk].hlo == R->hlo && (!b || ub[i].set < b)) b = ub[i].set;
        }
    }
    if (b) { rs_stolen = rs[b - 1].stub; rs_free(b - 1, PF_PARK); rc_s.steal++; return 1; }
    return 0;
}
#ifndef DC_NOSTATS
static uint32_t rs_clut(void) {   /* heap held by CLUT copies asleep (report) */
    uint32_t b = 0;
    for (int i = 0; i < UPL_MAX; i++) if (upl_asleep(i) && upl[i].cdat) b += (upl[i].cn & 0x1FF) * 4;
    return b;
}
#endif
