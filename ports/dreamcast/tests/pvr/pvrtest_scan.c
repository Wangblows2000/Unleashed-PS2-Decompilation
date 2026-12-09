/* Upload / view table test for the GS -> PVR backend (gs_pvr.c is compiled into this file, GS_PVR_DEV_CONVERT: the
 * test reads upl[] / views[] directly). A seeded workload with the tables full, the way the title screen runs them:
 * IMAGE uploads of 8..64 texel textures (CT32 / CT16 / T8 / T4) at page-aligned and unaligned GS blocks, replacing and
 * overlapping older ones (upl_release frees their views and VRAM), view_get on live uploads, inside them and on
 * unbound blocks (views converted at run time: they own VRAM, so the free order shows in the allocator), DT bindings
 * (dc_gs_pvr_bind_dt, half with a UV map: dc_gs_pvr_bind_dt_uv) overwritten by uploads, unbound, and looked up by block address, a flip per frame.
 * Every 10 frames: a digest of both tables (every field the lookups and releases decide), the VRAM state and the
 * lookup results so far. Two backend versions with the same digests bind and release identically
 * (tests/pvr/check_scan.py RUN_A RUN_B). Also: time per IMAGE upload start (xfer_begin: overlap release + DT
 * invalidation; the register block that ends with TRXDIR) and per view_get, with the tables full. */
#include "gs_pvr.c"

KOS_INIT_FLAGS(INIT_DEFAULT);

#define PK_QW 64
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int eop, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)eop << 15) | ((uint64_t)flg << 58) | ((uint64_t)(nreg & 15) << 60), regs);
}
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }

static uint8_t data[64 * 64 * 4] __attribute__((aligned(32)));
static uint32_t seed = 12345;
static uint32_t rnd(uint32_t n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
static uint64_t ns_begin, ns_get;
static uint32_t n_begin, n_get;

static void upload(uint32_t dbp, uint32_t psm, uint32_t w, uint32_t h) {
    uint32_t bpp = psm_bpp(psm), bytes = w * h * bpp / 8, dbw = w / 64 ? w / 64 : 1;
    giftag(4, 0, 0, 1, 0xE);
    qw(((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)psm << 56), 0x50);
    qw(0, 0x51); qw(w | ((uint64_t)h << 32), 0x52); qw(0, 0x53);
    uint64_t t0 = timer_ns_gettime64();
    flush();                                         /* TRXDIR: xfer_begin */
    ns_begin += timer_ns_gettime64() - t0; n_begin++;
    giftag((bytes + 15) / 16, 1, 2, 0, 0);
    flush();
    uint32_t r = rnd(1u << 24); memcpy(data + (r & 0x3FC) % bytes, &r, 4);   /* content changes (data filled once) */
    dc_gs_gif_stream((const uint64_t *)data, (bytes + 15) / 16);
}

static uint32_t lk = 2166136261u;
static void mix(uint32_t *h, uint32_t v) { for (int i = 0; i < 4; i++) { *h ^= (v >> (8 * i)) & 255; *h *= 16777619u; } }
static uint32_t digest(void) {
    uint32_t h = 2166136261u;
    mix(&h, (uint32_t)nviews);
    for (int k = 0; k < nviews; k++) {
        const view_t *v = &views[k];
        mix(&h, (uint32_t)v->upl); mix(&h, v->tbp0); mix(&h, v->px | v->py << 16); mix(&h, v->psm | v->tw << 8 | v->th << 16 | v->state << 24);
        mix(&h, v->baked | v->pal << 8 | v->alpha << 16 | v->borrow << 24); mix(&h, (uint32_t)(uintptr_t)v->vram); mix(&h, v->bytes);
        mix(&h, (uint32_t)v->toff); mix(&h, v->fmt); mix(&h, v->last_used); mix(&h, (uint32_t)(uintptr_t)v->dt); mix(&h, v->blocks);
        uint32_t du, dv; memcpy(&du, &v->dus, 4); memcpy(&dv, &v->dvs, 4); mix(&h, du); mix(&h, dv);   /* DT UV map */
    }
    for (int i = 0; i < UPL_MAX; i++) {
        const upl_t *U = &upl[i];
        mix(&h, U->used); if (!U->used) continue;
        mix(&h, U->dbp); mix(&h, U->bytes); mix(&h, U->seq); mix(&h, U->psm | U->done << 8);
    }
    mix(&h, vram_tex); mix(&h, (uint32_t)pvr_mem_available()); mix(&h, S.hits); mix(&h, S.conv); mix(&h, S.evict);
    return h;
}

static dc_tex fake[16];
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    gspriv[0x70 >> 3] = 0; dc_gs_pvr_priv_write(0x12000070, gspriv);       /* DISPFB1 = FBP 0 */
    gs_pvr_set_tex_budget(3u << 20);                                        /* eviction and recycling in play */
    static const uint8_t psms[4] = { 0, 2, 0x13, 0x14 };
    uint32_t dtb[16] = { 0 };
    for (uint32_t k = 0; k < sizeof data; k += 4) { uint32_t r = rnd(1u << 24) * 0x9E3779B1u; memcpy(data + k, &r, 4); }
    for (int k = 0; k < 16; k++) { fake[k].vram = (pvr_ptr_t)(uintptr_t)(0xA5000000u + 0x1000u * k); fake[k].w = fake[k].h = 64; fake[k].pvr_type = 1u << 27; }
    uint32_t got = 0, nul = 0, dtl = 0;
    for (int frame = 1; frame <= 120; frame++) {
        for (int u = 0; u < 24; u++) {
            uint32_t psm = psms[rnd(4)], tw = 3 + rnd(4), th = 3 + rnd(4);
            uint32_t dbp = rnd(10) < 7 ? 4608 + 32 * rnd((16384 - 4608 - 64) / 32) : 4608 + rnd(16384 - 4608 - 64);
            upload(dbp, psm, 1u << tw, 1u << th);
        }
        if (frame % 4 == 0) {
            int k = rnd(16); dtb[k] = 4608 + 32 * rnd((16384 - 4608) / 32);
            if (rnd(2)) dc_gs_pvr_bind_dt_uv(dtb[k], 1 + rnd(64), &fake[k], 0.625f, 0.6875f);
            else dc_gs_pvr_bind_dt(dtb[k], 1 + rnd(64), &fake[k]);
        }
        if (frame % 5 == 0) { int k = rnd(16); if (dtb[k]) dc_gs_pvr_unbind(dtb[k]); }
        for (int g = 0; g < 40; g++) {
            uint32_t r = rnd(20), tbp0, psm, tw, th;
            int i = -1;
            if (r < 16) { for (int t = 0; t < 8 && i < 0; t++) { int c = rnd(UPL_MAX); if (upl[c].used) i = c; } }
            if (i >= 0) {
                const upl_t *U = &upl[i];
                tbp0 = U->dbp; psm = U->psm; tw = __builtin_ctz(U->rrw); th = __builtin_ctz(U->rrh);
                if (r >= 12 && tw > 3) tw--;                                     /* second view of the same upload */
                if (r == 15) tbp0 += 1;                                          /* inside, not on a page boundary */
            } else if (r < 18) { int k = rnd(16); tbp0 = dtb[k] ? dtb[k] : 4608; psm = 0; tw = th = 6; }   /* DT */
            else { tbp0 = 4608 + rnd(16384 - 4608); psm = psms[rnd(4)]; tw = 3 + rnd(4); th = 3 + rnd(4); }
            uint64_t t0 = timer_ns_gettime64();
            view_t *v = view_get(tbp0, psm, tw, th, 0, 0, 0, 0, 0);
            ns_get += timer_ns_gettime64() - t0; n_get++;
            mix(&lk, v ? (uint32_t)(v - views) : 0xFFFFFFFFu); mix(&lk, (uint32_t)view_t4baked);
            if (v) { got++; if (v->dt) dtl++; } else nul++;
        }
        dc_gs_pvr_flip();
        if (frame % 10 == 0) {
            int used = 0, ndt = 0;
            for (int i = 0; i < UPL_MAX; i++) used += upl[i].used;
            for (int k = 0; k < nviews; k++) ndt += views[k].dt != NULL;
            printf("PVRSCAN: frame %d digest %08lx lookups %08lx | views %d dt %d uploads %d vram tex %lu free %lu\n", frame,
                   (unsigned long)digest(), (unsigned long)lk, nviews, ndt, used, (unsigned long)vram_tex, (unsigned long)pvr_mem_available());
        }
    }
    printf("PVRSCAN: lookups %lu bound %lu (DT %lu) none %lu | evict %lu conv %lu\n", (unsigned long)n_get, (unsigned long)got,
           (unsigned long)dtl, (unsigned long)nul, (unsigned long)S.evict, (unsigned long)S.conv);
    printf("PVRSCAN: time: upload start %lu x %lu ns, view_get %lu x %lu ns\n", (unsigned long)n_begin,
           (unsigned long)(ns_begin / n_begin), (unsigned long)n_get, (unsigned long)(ns_get / n_get));
    printf("PVRSCAN: done digest %08lx lookups %08lx\n", (unsigned long)digest(), (unsigned long)lk);
    for (;;) { dc_gs_pvr_flip(); }
    return 0;
}
