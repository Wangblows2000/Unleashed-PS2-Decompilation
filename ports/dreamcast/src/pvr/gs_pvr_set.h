/* gs_pvr_set.h: upload sets of src/pvr/gs_pvr.c (included there; the packets that name them: gs_pvr_run.h).
 * A set = the native-leaf uploads one upload packet of the game made: one texture asset (CLUT, level 0, mip levels) at one
 * GS address.  The game cycles its textures through a few GS addresses, so the same packets come back several times per
 * frame and each one overwrites the uploads of the one before (b196p Dragon Road: ~570 uploads a frame, under 1 % of them over
 * themselves).  An overwritten upload that belongs to a set falls asleep instead of being released: it leaves us[] and with
 * that every lookup, but its slot, records, CLUT copy, VRAM and views stay as they are; when its packet comes again
 * (gs_pvr_run.h) it is put back.  So a texture swap changes us[] and two bits per upload, nothing else (rs_wake).
 * Lifetime = the park's: asleep for PARK_TICKS presented frames, or VRAM / a slot / the same record elsewhere is needed,
 * and the set ends (rs_free): its sleeping uploads are freed or parked (their views freed, or ghosts of the parked copy), its
 * live ones are ordinary uploads again. */
typedef struct { uint32_t bb, rr, src; uint16_t nl, slot; } rst_t;   /* one transfer: BITBLTBUF high word, TRXREG (RRW | RRH << 16),
                                                                     * source, quadwords; its upload slot */
typedef struct {
    uint32_t stub, check, span; int32_t blk;   /* the asset's stub: address, contents */
    uint32_t bytes;                            /* of all transfers */
    uint32_t ser;                              /* dc_dma_chain_serial when the stub was last read and found in place */
    uint8_t n, nz, tick, nrec, next, xpos, nx; /* transfers (0: free entry), asleep, park_tick of the newest sleeper; ictx.nrec / .next
                                                * after the packet; xpos: transfers that write TRXPOS (bits); nx: see sh */
    rst_t t[RS_T];
} __attribute__((aligned(32))) rset_t;
_Static_assert(sizeof(rset_t) == 64, "rset_t: two cache lines");
static rset_t rs[RS_N];
#define SH_H(a) (((a) >> 5 ^ (a) >> 10 ^ (a) >> 16) & 255)
static uint8_t sh[256];                         /* sets by the source of their first transfer: 1 + the first, then rset_t.nx */
/* packets / transfers taken from a set, uploads woken; sets made, ended, ended for another upload of a record; upload packets
 * learned, of a form not known; uploads asleep now, at most; sets moved to another address */
static struct { uint32_t run, xfer, wake, made, lost, steal, no, other, nz, nz_peak, move; } rc_s;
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
static inline int upl_asleep(int i) { return (uz[i / 32] >> (i % 32)) & 1; }
static void upl_sleep(int i) {   /* a live set member overwritten (the caller keeps us[] with us_keep, as for upl_release) */
    rset_t *S1 = &rs[uset[i] - 1u];
    bs_epoch++;
    us_del(i);
    uz[i / 32] |= 1u << (i % 32);
    S1->nz++; S1->tick = (uint8_t)park_tick;
    DC_STAT(if (++rc_s.nz > rc_s.nz_peak) rc_s.nz_peak = rc_s.nz;
            if (uhv[i] && upl[i].vram) { gs_pvr_tex_stats.inl_vram -= upl[i].vbytes; gs_pvr_tex_stats.inl_park += upl[i].vbytes; });
}
static inline void upl_wake(int i) {   /* back at its GS address (the caller puts it into us[]) */
    uz[i / 32] &= ~(1u << (i % 32));
    DC_STAT(rc_s.nz--;
            if (uhv[i] && upl[i].vram) {
                gs_pvr_tex_stats.inl_park -= upl[i].vbytes; gs_pvr_tex_stats.inl_vram += upl[i].vbytes;
                gs_pvr_tex_stats.inl_reuse++; gs_pvr_tex_stats.inl_reuse_bytes += upl[i].vbytes; uc.swap++;
            });
}
/* the uploads uo[0..n) make room: us[] and uu are the caller's */
static void upl_leave(int n) {
    us_keep = 1;
    for (int j = 0; j < n; j++) if (uset[uo[j]]) upl_sleep(uo[j]); else upl_release(uo[j]);
    us_keep = 0;
}
/* the uploads s[] of S1, one by one: part of it is live, or an upload lies between its two */
static __attribute__((noinline)) void rs_wake_each(const uint16_t *s, int n) {
    for (int k = 0; k < n; k++) {
        const int i = s[k];
        if (!upl_asleep(i)) continue;
        const int kl = us_lt(ub1[i]), no = us_overlap_k(kl, ub0[i], uo);
        upl_leave(no);
        us_run_replace(kl - no, no, uo, i);
        upl_wake(i);
    }
}
/* The uploads of S1 that are asleep go back to their addresses, over what lies there. A set asleep as a whole goes in one step:
 * one place in us[] for the uploads it covers. */
static void rs_wake(rset_t *S1) {
    const int n = S1->n;
    uint16_t s[RS_T];
    int a = 0;
    _Static_assert(RS_T == 2, "rs_wake: two uploads at most");
    if (n == 2 && ub0[S1->t[1].slot] < ub0[S1->t[0].slot]) a = 1;
    s[0] = S1->t[a].slot; s[1] = S1->t[n - 1 - a].slot;      /* by address; n = 1: the same */
    if (S1->nz == n) {
        const uint32_t m0 = ub1[s[0]], m1 = ub0[s[1]], e = ub1[s[1]];
        const int k0 = us_from(ub0[s[0]]);
        int k = k0;
        for (; k < nus && ub0[us[k]] < e; k++) {
            const uint16_t i = us[k];
            if (ub0[i] >= m0 && ub1[i] <= m1) break;         /* between the two: it stays */
            uo[k - k0] = i;
        }
        if (k == nus || ub0[us[k]] >= e) {
            upl_leave(k - k0);
            us_run_put(k0, k - k0, uo, s, n);
            for (k = 0; k < n; k++) upl_wake(s[k]);
            S1->nz = 0;
            return;
        }
    }
    rs_wake_each(s, n);
    S1->nz = 0;
}
/* the set ends. why: PF_PARK: its sleepers' textures go to the park (the record may come by another way), else freed as
 * park_free does */
static void rs_free(unsigned s, int why) {
    rset_t *S1 = &rs[s];
    const unsigned n = S1->n;
    S1->n = 0; rc_s.lost++;
    uint8_t *h = &sh[SH_H(S1->stub)];
    while (*h != s + 1) h = &rs[*h - 1].nx;
    *h = S1->nx;
    for (unsigned k = 0; k < n; k++) uset[S1->t[k].slot] = 0;
    for (unsigned k = 0; k < n && S1->nz; k++) {
        const int i = S1->t[k].slot;
        if (!upl_asleep(i)) continue;
        upl_t *U = &upl[i];
        S1->nz--; DC_STAT(rc_s.nz--);
        bs_epoch++;
        const uint16_t vg = upl_ghosts(U, &U->vstamp);
        if (U->vram) {
            gs_pvr_tex_stats.inl_park -= U->vbytes;
            park_put(U, U->vstamp, vg);
            if (why >= 0) park_free(npark - 1, why);
        }
        if (U->cdat) { const pvtx_rec_t *C = &U->r0[U->cn >> 12]; cdat_put(U->cdat, U->cn & 0x1FF, C->hhi, C->hlo, U->cfp); }
        rc_put(U->r0, U->nr);
        uz[i / 32] &= ~(1u << (i % 32));
        memset(U, 0, sizeof *U); ub0[i] = ub1[i] = 0; uhv[i] = 0;
    }
    S1->nz = 0;
    while (upl_hi && !ub1[upl_hi - 1]) upl_hi--;
}
static void rs_age(void) {   /* once per flip, after the park's */
    for (unsigned s = 0; s < RS_N; s++) if (rs[s].n && rs[s].nz && (uint8_t)(park_tick - rs[s].tick) >= PARK_TICKS) rs_free(s, PF_AGE);
}
/* the set with sleepers that went to sleep first ends; returns the VRAM given back (1: none, but a slot), 0: no such set */
static uint32_t rs_evict(int why) {
    int b = -1; unsigned ba = 0;
    for (unsigned s = 0; s < RS_N; s++) {
        const unsigned a = (uint8_t)(park_tick - rs[s].tick);
        if (rs[s].n && rs[s].nz && (b < 0 || a > ba)) { b = (int)s; ba = a; }
    }
    if (b < 0) return 0;
    uint32_t got = 0;
    for (unsigned k = 0; k < rs[b].n; k++) if (upl_asleep(rs[b].t[k].slot)) got += upl[rs[b].t[k].slot].vbytes;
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
        if (uset[uo[k]]) upl_sleep(uo[k]); else { upl_release(uo[k]); if (slot < 0 || uo[k] < slot) slot = uo[k]; }
    us_keep = 0;
    if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;   /* lowest free slot: all from upl_hi up are free */
    if (__builtin_expect(slot < 0, 0)) {     /* sets end until there is one; the overlapped ones, all asleep, may be among them: */
        if (no) us_run_drop(k0, no, uo);     /* they leave us[] first (rs_free clears their ub0, by which us_del searches) */
        *kl = k0;
        while (slot < 0 && rs_evict(PF_FULL)) {
            slot = upl_free_lo();
            if (slot < 0 && upl_hi < UPL_MAX) slot = upl_hi;   /* the freed slots were the highest: rs_free lowered upl_hi */
        }
        return slot;
    }
    if (no) {
        ub0[slot] = (uint16_t)dbp; ub1[slot] = (uint16_t)(n1 < 0xFFFF ? n1 : 0xFFFF);
        us_run_replace(k0, no, uo, slot); us_repl++;
        *kl = -1;
    }
    return slot;
}
/* An upload of record R (fingerprint fp) outside its set, whose VRAM a sleeper holds: that set ends, its texture is parked.
 * Only asked when the park has none (else the data would be loaded again). */
static int rs_steal(const pvtx_rec_t *R, uint32_t fp) {
    for (unsigned s = 0; s < RS_N; s++) {
        if (!rs[s].n || !rs[s].nz) continue;
        for (unsigned k = 0; k < rs[s].n; k++) {
            const int i = rs[s].t[k].slot;
            const upl_t *U = &upl[i];
            if (upl_asleep(i) && uhv[i] && U->vram && U->vfp == fp && U->r0[U->vk].hlo == R->hlo) { rs_free(s, PF_PARK); rc_s.steal++; return 1; }
        }
    }
    return 0;
}
#ifndef DC_NOSTATS
static uint32_t rs_clut(void) {   /* heap held by CLUT copies asleep (report) */
    uint32_t b = 0;
    for (int i = 0; i < UPL_MAX; i++) if (upl_asleep(i) && upl[i].cdat) b += (upl[i].cn & 0x1FF) * 4;
    return b;
}
#endif
