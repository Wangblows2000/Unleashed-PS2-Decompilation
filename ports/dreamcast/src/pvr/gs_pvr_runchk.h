/* gs_pvr_runchk.h: test builds only (-DGS_PVR_RUN_CHECK). Old and new together: every packet gs_pvr_upl_run takes whole is also
 * identified transfer by transfer with the old code (inl_identify on the asset sequence as it was before the packet, reading
 * the leaf) and laid into a model of the GS upload table that knows nothing of sets (cm: ranges with the identity of the
 * record on them, overlapped ranges go, as xfer_start; the transfers of the old path and the render targets update it too).
 * Compared: the upload at the transfer's address (geometry, records, data fingerprint and CLUT entries read anew from the
 * leaf; one texture in 16 whole against VRAM, the others' first and last 64 bytes), then the whole table.
 * And every view a draw gets (view_chk) is compared with a look-up that uses no index, chain or cached view. */
static struct { uint32_t run, xfer, data, view, bad; } ck;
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
static int ck_live(uint32_t b, int inside) {   /* the live upload that begins at block b (inside: holds it), over all slots */
    for (int i = 0; i < UPL_MAX; i++) if (upl_live_at(i) && (ub[i].b0 == b || (inside && ub[i].b0 < b && b < ub[i].b1))) return i;
    return -1;
}
/* v: what view_get answered. Expected: the DT binding at TBP0, else the record of the upload there that this TEX0 names, with its
 * CLUT pairing and every band in place, bound to the upload's VRAM, which still holds that record's data (its fingerprint) */
static void view_chk(const view_t *v, uint32_t tbp0, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm) {
    const pvtx_rec_t *R = NULL;
    int t4 = 0;
    ck.view++;
    if (!baked) for (int k = 0; k < npv; k++) if (views[k].dt && views[k].blk == tbp0) { if (v != &views[k]) ck_bad("view: DT binding", tbp0, psm, 0); return; }
    if (v && v->dt) { ck_bad("view: DT elsewhere", tbp0, v->blk, 0); return; }
    const int u = ck_live(tbp0, 1), c = baked ? ck_live(cbp, 0) : -1;
    const upl_t *U = u >= 0 ? &upl[u] : NULL, *C = c >= 0 ? &upl[c] : NULL;
    if (C && (!C->done || C->rrw * C->rrh > 256 || (cpsm ? C->psm != 2 && C->psm != 10 : C->psm != 0))) C = NULL;
    if (baked && !C) ck_bad("view: CLUT upload", tbp0, cbp, cpsm);
    if (U && !U->inl) return;                       /* pack textures: the view's own VRAM */
    for (uint32_t k = 0; U && U->done && U->r0 && ub[u].b0 == tbp0 && k < U->nr && !R; k++) {
        const pvtx_rec_t *r = &U->r0[k];
        if (r->kind != PVTX_TEX || r->psm != psm || (r->twth & 15) != tw || r->twth >> 4 != th) continue;
        if (r->flags & PVTX_FL_BAKED) {
            if (!baked) { t4 = psm == 0x14; continue; }
            if (!C || (uint32_t)C->id != r->aux) continue;
        } else if (baked && psm != 0x13) continue;
        uint32_t nb = (r->flags & PVTX_FL_BANDS) >> 4, have = 0;
        for (uint32_t b = 1; b <= nb; b++) {
            const int i = ck_live(tbp0 + b * ((U->bytes + 255) / 256), 0);
            for (uint32_t q = 0; i >= 0 && upl[i].done && upl[i].r0 && q < upl[i].nr; q++) if (upl[i].r0[q].kind == PVTX_KNOWN && upl[i].r0[q].aux == r->hlo) { have++; break; }
        }
        if (have == nb) R = r;
    }
    if (!v) {
        if ((R && U->vram) || (!R && t4 != view_t4baked))
            if (view_live < VIEW_MAX) ck_bad(R ? "view: not drawn" : "view: T4 marker", tbp0, psm | tw << 8 | th << 16, cbp);
        return;
    }
    if (!R) { ck_bad("view: drawn, none expected", tbp0, psm | tw << 8 | th << 16, cbp); return; }
    const int pal = R->flags & PVTX_FL_BAKED ? 0 : R->psm == 0x14 ? 4 : R->psm == 0x13 ? 8 : 0;
    if (v->upl != u || v->state != 1 || v->ghost || v->last_used != frame_no || !v->borrow || R != &U->r0[U->vk]) ck_bad("view: upload", tbp0, (uint32_t)v->upl, (uint32_t)u);
    if (!U->vram || v->vram != U->vram || v->toff != U->vtoff) { ck_bad("view: VRAM", tbp0, (uint32_t)(uintptr_t)v->vram, (uint32_t)(uintptr_t)U->vram); return; }
    if (v->psm != psm || v->w != 1u << tw || v->h != 1u << th || v->ns != (R->fmt & 15) || v->pal != pal ||
        (v->kb & 3) != (R->flags & PVTX_FL_AMIN) >> PVTX_FL_AMIN_SHIFT || v->amask != (pal == 4 && (R->aux & PVTX_PAL4_MASK) ? (uint16_t)R->aux : 0) ||
        (!pal && (v->fmt != (R->fmt & ~PVTX_FMT_NS) || v->alpha != ((R->flags & PVTX_FL_KIND) != 0)))) ck_bad("view: record", tbp0, R->hlo, v->fmt);
    {   /* rec_fp over the VRAM copy */
        const uint32_t ns = R->fmt & PVTX_FMT_NS, wh = ((1u << tw) >> (ns & 3)) * ((1u << th) >> (ns >> 2)), n = R->size < 64 ? R->size : 64;
        const uint32_t pre = R->flags & PVTX_FL_VQ ? 2048 - (R->size - wh / 4) : 0;
        const volatile uint32_t *p = (const volatile uint32_t *)((uintptr_t)U->vram + U->vtoff + pre);
        uint32_t a[16], b[16];
        for (uint32_t k = 0; k < n / 4; k++) { a[k] = p[k]; b[k] = p[(R->size - n) / 4 + k]; }
        if (((uint32_t)pvr_hash(a, n) ^ (uint32_t)(pvr_hash(b, n) >> 32)) != U->vfp) ck_bad("view: data", tbp0, R->hlo, U->vfp);
    }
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
        const uint32_t dbp = RS_BB(S1, k) & 0x3FFF, psm = (RS_BB(S1, k) >> 24) & 0x3F, w = S1->rr[k] & 0xFFFF, h = S1->rr[k] >> 16;
        const uint32_t bytes = (w * h * psm_bpp(psm) + 7) / 8, n1 = dbp + (bytes + 255) / 256;
        const pvn_blk_t *B = NULL; const uint8_t *ba = NULL; uint32_t i = 0, j = 0;
        ck.xfer++;
        const int id = inl_identify(bytes, (const void *)(uintptr_t)RS_SRC(S1, k), S1->nl[k] * 16u, &B, &ba, &i, &j);
        lw.n = 0;
        if (!id) { ck_bad("not identified", RS_SRC(S1, k), dbp, k); break; }
        const pvtx_rec_t *R = (const pvtx_rec_t *)(B + 1) + i;
        const uint32_t nr = j - i > 2 ? 2 : j - i;
        cm_put(dbp, n1, R->hhi, R->hlo);
        const int u = us_start(dbp);
        if (u < 0) { ck_bad("no upload", RS_SRC(S1, k), dbp, k); continue; }
        const upl_t *U = &upl[u];
        if (!U->inl || !U->done || ub[U - upl].b0 != dbp || U->bytes != bytes || U->rrw != w || U->rrh != h || U->psm != psm || ub[u].b1 != n1 || U->nr != nr ||
            memcmp(U->r0, R, nr * sizeof *R) || U->id != (((uint64_t)R->hhi << 32) | R->hlo)) { ck_bad("upload", RS_SRC(S1, k), dbp, U->nr); continue; }
        int tex = 0, clut = 0;
        for (uint32_t c = 0; c < nr; c++) {
            const uint8_t *d = ba + R[c].off;
            if (R[c].kind == PVTX_TEX && !tex) {
                tex = 1;
                if (!U->vram || U->vk != c || rec_fp(&U->r0[c], d) != U->vfp) ck_bad("fingerprint", RS_SRC(S1, k), dbp, c);
                else { const uint32_t e = ck_vram(U, &U->r0[c], d, !(rr++ & 15)); ck.data++; if (e) ck_bad("VRAM", RS_SRC(S1, k), dbp, e); }
                int g = 0;
                for (uint16_t x = U->vhead; x; x = views[x - 1].unext) g += views[x - 1].upl == u && views[x - 1].ghost != 1 && (views[x - 1].state != 1 || views[x - 1].vram == U->vram);
                if (U->vhead && !g) ck_bad("views", RS_SRC(S1, k), dbp, g);
            } else if (R[c].kind == PVTX_CLUT && !clut && R[c].fmt && R[c].fmt <= 256) {
                uint32_t e[64], bad = 0;
                clut = 1;
                if (!U->cdat) { ck_bad("CLUT copy", RS_SRC(S1, k), dbp, c); continue; }
                for (uint32_t o = 0; o < R[c].fmt; o += 64) { const uint32_t m = R[c].fmt - o < 64 ? R[c].fmt - o : 64; lrd(e, d + o * 4, m * 4); bad |= memcmp(e, U->cdat + o, m * 4) != 0; }
                if (bad) ck_bad("CLUT", RS_SRC(S1, k), dbp, c);
            }
        }
    }
    if (ictx.stub != keep.stub || ictx.next != keep.next || ictx.check != keep.check || ictx.nrec != keep.nrec || ictx.span != keep.span || ictx.ba != keep.ba)
        ck_bad("sequence", (uint32_t)(uintptr_t)ictx.stub, ictx.next, keep.next);
    int j = 0;
    for (int k = 0; k < ncm; k++) {                    /* (a CLUT, 4 blocks at most, can be gone before its blocks are written over: rs_pic) */
        const int u = j < nus ? us[j] : -1;
        if (u >= 0 && cm[k].b0 == ub[u].b0 && cm[k].b1 == ub[u].b1 && (cm[k].hlo | cm[k].hhi) == ((uint32_t)upl[u].id | (uint32_t)(upl[u].id >> 32)) && upl_live_at(u) && !upl_asleep(u)) { j++; continue; }
        if (cm[k].b1 - cm[k].b0 > 4) { ck_bad("table", cm[k].b0, u >= 0 ? ub[u].b0 : 0, S1->stub); break; }
    }
    if (j != nus) ck_bad("table: more", (uint32_t)j, (uint32_t)nus, S1->stub);
    for (int k = 1; k < nus; k++) if (ub[us[k]].b0 < ub[us[k - 1]].b1) { ck_bad("order", (uint32_t)k, ub[us[k]].b0, 0); break; }
    (void)kb;
}
