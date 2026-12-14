#!/usr/bin/env python3
"""mk_lwchk.py SRC DST: test-only copy of src/pvr/gs_pvr.c that cross-checks the upload bookkeeping cuts (docs/PVR.md,
"Upload bookkeeping cuts") against the b93 way at run time: every leaf read served by the window (lw) against a direct
lrd, rec_fp against its two separate reads, every fingerprint-memo (fpm) hit against rec_fp, every skipped stub probe
(inl_nonstub) against the read, park_take against the full-compare scan (and park_k against park[]), us[] after every
run replace (sorted by ub0, used bits = entries). Prints "LWCHK: ..." after the GS-PVR tables line; every "bad" must
be 0. Build the game with DST in place of src/pvr/gs_pvr.c (never shipped):
  python3 tests/pvr/mk_lwchk.py src/pvr/gs_pvr.c /tmp/x.c && cp src/pvr/gs_pvr.c /tmp/keep.c && cp /tmp/x.c src/pvr/gs_pvr.c
"""
import sys
s = open(sys.argv[1]).read()
def rep(a, b):
    global s
    assert s.count(a) == 1, a[:70]
    s = s.replace(a, b)
rep("""static void lrdw(void *dst, const void *p, uint32_t n) {
    const uint8_t *w = lw_at(p, n);
    if (w) memcpy(dst, w, n); else lrd(dst, p, n);
}
static const uint8_t *lget(uint8_t *tmp, const void *p, uint32_t n) {   /* the bytes [p, p + n): window or tmp */
    const uint8_t *w = lw_at(p, n);
    if (w) return w;
    lrd(tmp, p, n);
    return tmp;
}""", """static uint32_t chk_served, chk_bad, chk_fp, chk_fpbad, chk_pk, chk_pkbad, chk_win, chk_fpm, chk_fpmbad, chk_ns, chk_nsbad,
                chk_us, chk_usbad, chk_pv, chk_pvbad;
static uint8_t chk_buf[4096] __attribute__((aligned(8)));
static void chk_w(const uint8_t *w, const void *p, uint32_t n) {
    chk_served++;
    if (n > sizeof chk_buf) { chk_bad++; return; }
    lrd(chk_buf, p, n);
    if (memcmp(chk_buf, w, n)) chk_bad++;
}
static void lrdw(void *dst, const void *p, uint32_t n) {
    const uint8_t *w = lw_at(p, n);
    if (w) { memcpy(dst, w, n); chk_w(w, p, n); } else lrd(dst, p, n);
}
static const uint8_t *lget(uint8_t *tmp, const void *p, uint32_t n) {   /* the bytes [p, p + n): window or tmp */
    const uint8_t *w = lw_at(p, n);
    if (w) { chk_w(w, p, n); return w; }
    lrd(tmp, p, n);
    return tmp;
}""")
rep("""    return (uint32_t)pvr_hash(hp, n) ^ (uint32_t)(pvr_hash(tp, n) >> 32);
}""", """    const uint32_t r = (uint32_t)pvr_hash(hp, n) ^ (uint32_t)(pvr_hash(tp, n) >> 32);
    {   /* b93: two separate reads */
        uint8_t h0[64] __attribute__((aligned(8))), t0[64] __attribute__((aligned(8)));
        lrd(h0, d, n); lrd(t0, d + R->size - n, n);
        chk_fp++;
        if (((uint32_t)pvr_hash(h0, n) ^ (uint32_t)(pvr_hash(t0, n) >> 32)) != r) chk_fpbad++;
    }
    return r;
}""")
rep("""static int park_take(const pvtx_rec_t *R, uint32_t fp) {   /* index of the parked copy of record R, -1 if none */
    const uint32_t k = R->hlo ^ fp;""", """static int park_take0(const pvtx_rec_t *R, uint32_t fp) {
    for (int j = 0; j < npark; j++) {
        const park_t *e = &park[j];
        if (e->hlo == R->hlo && e->hhi == R->hhi && e->usize == R->usize && e->word == rec_word(R) && e->fmt == R->fmt &&
            e->size == R->size && e->aux == R->aux && e->fp == fp) return j;
    }
    return -1;
}
static int park_take1(const pvtx_rec_t *R, uint32_t fp);
static int park_take(const pvtx_rec_t *R, uint32_t fp) {
    for (int j = 0; j < npark; j++) if (park_k[j] != (park[j].hlo ^ park[j].fp)) chk_pkbad++;
    const int a = park_take0(R, fp), b = park_take1(R, fp);
    chk_pk++;
    if (a != b) chk_pkbad++;
    return b;
}
static int park_take1(const pvtx_rec_t *R, uint32_t fp) {   /* index of the parked copy of record R, -1 if none */
    const uint32_t k = R->hlo ^ fp;""")
TAIL = "U_(rc_live), U_(rc_peak), U_(RC_MAX), U_(rc_ovf), U_(us_repl), U_(fpm_hit)" + (", U_(pview_back));\n" if "pview_back++" in s else ");\n")
rep(TAIL, TAIL + """    printf("LWCHK: windows %u served %u bad %u | fp %u bad %u | park_take %u bad %u | fpm %u bad %u | nonstub %u bad %u | "
           "us %u bad %u\\n", U_(chk_win), U_(chk_served), U_(chk_bad), U_(chk_fp), U_(chk_fpbad), U_(chk_pk), U_(chk_pkbad),
           U_(chk_fpm), U_(chk_fpmbad), U_(chk_ns), U_(chk_nsbad), U_(chk_us), U_(chk_usbad));
    printf("LWCHK: pviews %u bad %u\\n", U_(chk_pv), U_(chk_pvbad));
""")
rep("lrd(lw.b, a, wn); lw.a = (uintptr_t)a; lw.n = wn; }", "lrd(lw.b, a, wn); lw.a = (uintptr_t)a; lw.n = wn; chk_win++; }")
rep("lrd(lw.b + 16, a + 16, wn - 16); lw.a = (uintptr_t)a; lw.n = wn;", "lrd(lw.b + 16, a + 16, wn - 16); lw.a = (uintptr_t)a; lw.n = wn; chk_win++;")
rep("""    if (fpm[h].ba == ba && fpm[h].check == ictx.check && fpm[h].idx == idx) { fpm_hit++; return fpm[h].fp; }""",
    """    if (fpm[h].ba == ba && fpm[h].check == ictx.check && fpm[h].idx == idx) {
        fpm_hit++; chk_fpm++;
        if (rec_fp(R, d) != fpm[h].fp) chk_fpmbad++;
        return fpm[h].fp;
    }""")
rep("""    const pvn_blk_t *B = inl_nonstub(a) ? NULL : stub_block(a, avail, &check, &span, &ba, &ib[ibk ^ 1]);""",
    """    const int ns_ = inl_nonstub(a);
    if (ns_) { pvn_stub_t t_; lrd(&t_, a, sizeof t_); chk_ns++; if (t_.magic == PVN_MAGIC) chk_nsbad++; }
    const pvn_blk_t *B = ns_ ? NULL : stub_block(a, avail, &check, &span, &ba, &ib[ibk ^ 1]);""")
rep("""        us_run_replace(k0, no, uo, slot); us_repl++;""",
    """        us_run_replace(k0, no, uo, slot); us_repl++;
        {   /* us[] sorted by ub0, every entry used, count = used bits */
            unsigned bits = 0;
            for (unsigned w = 0; w < UPL_MAX / 32; w++) bits += __builtin_popcount(uu[w]);
            if (bits != (unsigned)nus) chk_usbad++;
            for (int q = 0; q < nus; q++) {
                if (!(uu[us[q] / 32] & (1u << (us[q] % 32)))) chk_usbad++;
                if (q && ub0[us[q - 1]] >= ub0[us[q]]) chk_usbad++;
            }
            chk_us++;
        }""")
if "pview_back++" in s:   # a relinked view against the one view_load makes for it now
    rep("static uint32_t pview_back;", "static uint32_t pview_back;\nstatic int view_load(view_t *V);")
    rep("""                        view_link(v);
                        if (++view_live > view_peak) view_peak = view_live;
                        pview_back++;""", """                        view_link(v);
                        if (++view_live > view_peak) view_peak = view_live;
                        pview_back++;
                        {
                            view_t t_ = *v;
                            t_.vram = NULL; t_.toff = 0; t_.bytes = 0; t_.borrow = 0; t_.rec = NULL; t_.fmt = 0; t_.nsu = t_.nsv = 0;
                            t_.pal = 0; t_.alpha = 0; t_.amin = 0; t_.amask = 0;
                            const int rc_ = view_load(&t_);
                            chk_pv++;
                            if (rc_ || t_.vram != v->vram || t_.toff != v->toff || t_.bytes != v->bytes || t_.borrow != v->borrow ||
                                t_.rec != v->rec || t_.fmt != v->fmt || t_.nsu != v->nsu || t_.nsv != v->nsv || t_.pal != v->pal ||
                                t_.alpha != v->alpha || t_.amin != v->amin || t_.amask != v->amask || t_.w != v->w || t_.h != v->h)
                                chk_pvbad++;
                        }""")
open(sys.argv[2], 'w').write(s)
