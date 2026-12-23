/* gs_pvr_runchk.h: test builds only (-DGS_PVR_RUN_CHECK). Old and new together: every packet gs_pvr_upl_run takes whole is also
 * identified transfer by transfer with the old code (inl_identify on the asset sequence as it was before the packet, reading
 * the leaf) and laid into a model of the GS upload table that knows nothing of sets (cm: ranges with the identity of the
 * record on them, overlapped ranges go, as xfer_start; the transfers of the old path and the render targets update it too).
 * Compared: the upload at the transfer's address (geometry, records, data fingerprint and CLUT entries read anew from the
 * leaf; one texture in 16 whole against VRAM, the others' first and last 64 bytes), then the whole table. */
static struct { uint32_t run, xfer, data, bad; } ck;
static void ck_bad(const char *w, uint32_t a, uint32_t b, uint32_t c) { if (++ck.bad <= 40) printf("SETCHK %s %08lx %08lx %08lx\n", w, (unsigned long)a, (unsigned long)b, (unsigned long)c); }
static uint32_t ck_vram(const upl_t *U, const pvtx_rec_t *R, const uint8_t *d, int all) {   /* bytes that differ in VRAM */
    const uint32_t ns = R->fmt & PVTX_FMT_NS, wh = ((1u << (R->twth & 15)) >> (ns & 3)) * ((1u << (R->twth >> 4)) >> (ns >> 2));
    const uint32_t pre = R->flags & PVTX_FL_VQ ? 2048 - (R->size - wh / 4) : 0;
    const volatile uint32_t *v = (const volatile uint32_t *)((uintptr_t)U->vram + U->vtoff + pre);
    uint32_t b[16], bad = 0;
    for (uint32_t o = 0; o + 64 <= R->size; o = all || o + 128 > R->size ? o + 64 : ((R->size - 64) & ~31u)) {
        lrd(b, d + o, 64);
        for (int k = 0; k < 16; k++) bad += v[o / 4 + k] != b[k];
    }
    return bad;
}
static void run_chk(const rset_t *S1, const uint32_t *q, const void *ic) {
    static blkcopy_t kb;
    const __typeof__(ictx) keep = ictx;
    static uint32_t rr;
    (void)q;
    memcpy(&ictx, ic, sizeof ictx);
    if (ictx.blk) { memcpy(&ib[ibk], (const uint8_t *)ic + sizeof ictx, sizeof ib[0]); ictx.blk = &ib[ibk].h; }
    ck.run++;
    for (uint32_t k = 0; k < S1->n; k++) {
        const uint32_t dbp = S1->t[k].bb & 0x3FFF, psm = (S1->t[k].bb >> 24) & 0x3F, w = S1->t[k].rr & 0xFFFF, h = S1->t[k].rr >> 16;
        const uint32_t bytes = (w * h * psm_bpp(psm) + 7) / 8, n1 = dbp + (bytes + 255) / 256;
        const pvn_blk_t *B = NULL; const uint8_t *ba = NULL; uint32_t i = 0, j = 0;
        ck.xfer++;
        const int id = inl_identify(bytes, (const void *)(uintptr_t)S1->t[k].src, S1->t[k].nl * 16u, &B, &ba, &i, &j);
        lw.n = 0;
        if (!id) { ck_bad("not identified", S1->t[k].src, dbp, k); break; }
        const pvtx_rec_t *R = (const pvtx_rec_t *)(B + 1) + i;
        const uint32_t nr = j - i > 2 ? 2 : j - i;
        cm_put(dbp, n1, R->hhi, R->hlo);
        const int u = us_start(dbp);
        if (u < 0) { ck_bad("no upload", S1->t[k].src, dbp, k); continue; }
        const upl_t *U = &upl[u];
        if (!U->inl || !U->done || U->dbp != dbp || U->bytes != bytes || U->rrw != w || U->rrh != h || U->psm != psm || ub1[u] != n1 || U->nr != nr ||
            memcmp(U->r0, R, nr * sizeof *R) || U->id != (((uint64_t)R->hhi << 32) | R->hlo)) { ck_bad("upload", S1->t[k].src, dbp, U->nr); continue; }
        int tex = 0, clut = 0;
        for (uint32_t c = 0; c < nr; c++) {
            const uint8_t *d = ba + R[c].off;
            if (R[c].kind == PVTX_TEX && !tex) {
                tex = 1;
                if (!U->vram || U->vk != c || rec_fp(&U->r0[c], d) != U->vfp) ck_bad("fingerprint", S1->t[k].src, dbp, c);
                else { const uint32_t e = ck_vram(U, &U->r0[c], d, !(rr++ & 15)); ck.data++; if (e) ck_bad("VRAM", S1->t[k].src, dbp, e); }
                int g = 0;
                for (uint16_t x = U->vhead; x; x = views[x - 1].unext) g += views[x - 1].upl == u && views[x - 1].ghost != 3 && views[x - 1].ghost != 1 && (views[x - 1].ghost != 2 || views[x - 1].tbp0 == dbp);
                if (U->vhead && !g) ck_bad("views", S1->t[k].src, dbp, g);
            } else if (R[c].kind == PVTX_CLUT && !clut && R[c].fmt && R[c].fmt <= 256) {
                uint32_t e[64], bad = 0;
                clut = 1;
                if (!U->cdat) { ck_bad("CLUT copy", S1->t[k].src, dbp, c); continue; }
                for (uint32_t o = 0; o < R[c].fmt; o += 64) { const uint32_t m = R[c].fmt - o < 64 ? R[c].fmt - o : 64; lrd(e, d + o * 4, m * 4); bad |= memcmp(e, U->cdat + o, m * 4) != 0; }
                if (bad) ck_bad("CLUT", S1->t[k].src, dbp, c);
            }
        }
    }
    if (ictx.stub != keep.stub || ictx.next != keep.next || ictx.check != keep.check || ictx.nrec != keep.nrec || ictx.span != keep.span || ictx.ba != keep.ba)
        ck_bad("sequence", (uint32_t)(uintptr_t)ictx.stub, ictx.next, keep.next);
    if (nus != ncm) ck_bad("table size", (uint32_t)nus, (uint32_t)ncm, S1->stub);
    for (int k = 0; k < nus && k < ncm; k++) {
        const int u = us[k];
        if (cm[k].b0 != ub0[u] || cm[k].b1 != ub1[u] || (cm[k].hlo | cm[k].hhi) != ((uint32_t)upl[u].id | (uint32_t)(upl[u].id >> 32)) || !upl_live_at(u) || upl_asleep(u)) { ck_bad("table", cm[k].b0, ub0[u], S1->stub); break; }
        if (k && ub0[u] < ub1[us[k - 1]]) { ck_bad("order", (uint32_t)k, ub0[u], 0); break; }
    }
    (void)kb;
}
