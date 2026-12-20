/* Real-mesh corpus loader (vmc.h).  TEST ONLY: never linked into the game. */
#include <string.h>
#include "vmc.h"
#ifdef VMC_NNMESH
#include "dc_nnmesh.h"
#endif
#include "dc_vu1.h"

int vmc_open(vmc_t *v, const void *blob, uint32_t size) {
    const vmc_hdr_t *h = (const vmc_hdr_t *)blob;
    if (size < sizeof *h || memcmp(h->magic, "VMC1", 4) || h->version != 1 || h->total > size || ((uintptr_t)blob & 15)) return -1;
    v->base = (const uint8_t *)blob; v->h = h;
    v->m = (const vmc_mesh_t *)(v->base + h->off_mesh);
    v->s = (const vmc_stream_t *)(v->base + h->off_stream);
    v->str = (const char *)(v->base + h->off_str);
    v->cur_prog = 0xFFFFFFFFu; v->lib_done = 0;
    return 0;
}

void (*vmc_vu_hook)(void);
#ifdef VMC_VIF1RUN
unsigned vmc_vifcnt[0x80], vmc_vifb[2]; uint32_t vmc_vifcyc[2] = { 1, 1 };
#endif
int vmc_feed_vif(const uint32_t *w, uint32_t n) {
#ifdef VMC_VIF1RUN   /* the game's VIF1 path (dc_ps2hw.c vif_stream): dc_vu1_vif1_run over each run of whole codes */
    unsigned *const vifcnt = vmc_vifcnt;     /* file scope: tests compare the VIF counters two paths leave */
#define ub vmc_vifb[0]
#define mb vmc_vifb[1]
#define cl vmc_vifcyc[0]
#define wl vmc_vifcyc[1]                     /* the snooped STCYCL (every STCYCL goes through vif1_run or the code below) */
#endif
#ifdef VMC_NNMESH     /* the walker's hook A (dc_nnmesh.h): a registered packet through dc_nnmesh_run */
    const dc_nnmesh_t *nm = 0;
    if (!vmc_vu_hook) { dc_nnmesh_register(w, n); nm = dc_nnmesh_lookup(w, n); }
#endif
    while (n) {
#ifdef VMC_VIF1RUN
        if (!vmc_vu_hook) {
#ifdef VMC_NNMESH
            const uint32_t k = nm ? dc_nnmesh_run(nm, w, n, vifcnt, &ub, &mb, &cl, &wl) : dc_vu1_vif1_run(w, n, vifcnt, &ub, &mb, &cl, &wl);
            nm = 0;
#else
            const uint32_t k = dc_vu1_vif1_run(w, n, vifcnt, &ub, &mb, &cl, &wl);
#endif
            w += k; n -= k;
            if (!n) break;
        }
        if (((*w >> 24) & 0x7F) == 0x01) { cl = *w & 0xFF; wl = (*w >> 8) & 0xFF; }
#endif
        uint32_t code = *w++, cmd = (code >> 24) & 0x7F, imm = code & 0xFFFF; n--;
        if (cmd == 0x00) continue;                                            /* NOP */
        if (cmd == 0x50 || cmd == 0x51) {                                     /* DIRECT / DIRECTHL: qword-aligned GIF data */
            uint32_t q = imm ? imm : 65536;
            while (((uintptr_t)w & 15) && n) { w++; n--; }
            if (n < 4 * q) return -1;
            dc_gif_stream((const uint64_t *)w, q); w += 4 * q; n -= 4 * q;
            continue;
        }
        int r = dc_vu1_vifcode(code, w, n);
        if (r < 0 || (uint32_t)r > n) return -1;
        w += r; n -= (uint32_t)r;
        if (vmc_vu_hook && (cmd == 0x14 || cmd == 0x15 || cmd == 0x17)) vmc_vu_hook();   /* tests: after each VU1 run */
    }
    return 0;
}
#undef ub
#undef mb
#undef cl
#undef wl

#ifdef VMC_DMA
extern void dc_hw_w32(uint32_t a, uint64_t v);
static uint64_t chain[2 * 8] __attribute__((aligned(16)));
static int kick_dma(const vmc_t *v, const uint32_t *si, int ns) {
    int q = 0;
    for (int k = 0; k < ns; k++) {                                            /* REF tag: qwc | id 3, addr; VIF words NOP */
        const vmc_stream_t *s = &v->s[si[k]];
        chain[2 * q] = (uint64_t)s->qwc | (3ull << 28) | ((uint64_t)(((uintptr_t)(v->base + s->off)) & 0x0FFFFFF0u) << 32);
        chain[2 * q + 1] = 0; q++;
    }
    chain[2 * q] = 7ull << 28; chain[2 * q + 1] = 0;                          /* END, qwc 0 */
    dc_hw_w32(0x10009020u, 0);                                                /* D1_QWC */
    dc_hw_w32(0x10009030u, ((uintptr_t)chain) & 0x0FFFFFF0u);                 /* D1_TADR */
    dc_hw_w32(0x10009000u, 0x105);                                            /* D1_CHCR: DIR from memory, chain, STR */
    return 0;
}
#endif

int vmc_kick(vmc_t *v, uint32_t i, int path) {
    if (i >= v->h->nmesh) return -1;
    const vmc_mesh_t *m = &v->m[i];
    uint32_t si[4]; int ns = 0;
    if (!v->lib_done) { si[ns++] = m->s_lib; v->lib_done = 1; }
    if (v->cur_prog != m->s_prog) { si[ns++] = m->s_prog; v->cur_prog = m->s_prog; }
    si[ns++] = m->s_const; si[ns++] = m->s_mesh;
    if (path == VMC_PATH_DMA) {
#ifdef VMC_DMA
        return kick_dma(v, si, ns);
#else
        return -1;
#endif
    }
    for (int k = 0; k < ns; k++) {
        uint32_t n; const uint32_t *w = vmc_stream(v, si[k], &n);
        if (vmc_feed_vif(w, n)) return -1;
    }
    return 0;
}
