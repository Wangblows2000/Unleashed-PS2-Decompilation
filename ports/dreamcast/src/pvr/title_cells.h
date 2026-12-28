/* Title screen: its layers cell by cell (pvr_ta.c ta_scene, behind tz_lead; host test: tests/pvr/title_cells.sh).
 * The title draws some thirty large textured quads over the whole screen, all blended: 8.8 layers a pixel, 28 ms of PVR time (pvr_fill, estimate).
 * title_masks.h knows of each of those textures, in 16 x 16 cells, which cells hold nothing (left out) and which are opaque. An opaque cell
 * drawn at full vertex alpha goes to the opaque list and hides what lies below it, light layers included: each run gets a depth of its own,
 * rising in drawing order, and the test GEQUAL; only the opaque cells write depth. The order among the blended layers stays as it is.
 * Only where the title's mode runs (dc_title_shown), nothing in the opaque list wrote depth, no punch-through entries, one clip rectangle and 2D
 * strips that test nothing and write no depth; in any other scene nothing is changed. The new runs are written behind the list's last entry. */
#define TC_Z(k) (0x3F800000u + (uint32_t)(k) * 0x8000u)     /* 1 + k / 256 */
#define TC_RUNS 200u
typedef struct { uint32_t key; uint16_t any[16], op[16]; } tc_mask_t;       /* bit = cell of a row, u upwards; op: every texel a bilinear sample may take is opaque */
static const tc_mask_t *tc_find(uint32_t tcw);
#ifndef TC_HOST
#include "title_masks.h"
extern int gs_pvr_tex_keys(uint32_t (*out)[2], int max) __attribute__((weak));  /* gs_pvr.c: address in a TCW and record hash (low word) of the textures in VRAM */
static struct { uint32_t adr; const tc_mask_t *m; } tc_v[64];                   /* of the scene: masks by texture address */
static int tc_vn;
static void tc_views(void) {
    uint32_t v[256][2];
    const int n = gs_pvr_tex_keys ? gs_pvr_tex_keys(v, 256) : 0;
    tc_vn = 0;
    for (int i = 0; i < n && tc_vn < 64; i++) {
        uint32_t a = 0, b = sizeof tc_masks / sizeof *tc_masks;
        while (a < b) { const uint32_t c = (a + b) / 2; if (tc_masks[c].key < v[i][1]) a = c + 1; else b = c; }
        if (a < sizeof tc_masks / sizeof *tc_masks && tc_masks[a].key == v[i][1]) { tc_v[tc_vn].adr = v[i][0]; tc_v[tc_vn++].m = &tc_masks[a]; }
    }
}
static const tc_mask_t *tc_find(uint32_t tcw) {
    for (int i = 0; i < tc_vn; i++) if (tc_v[i].adr == (tcw & 0x1FFFFF)) return tc_v[i].m;
    return NULL;
}
#endif
static uint32_t tc_need, tc_hdr[8];                         /* header still to be written before the next strip */
static inline uint32_t *tc_put(void) {                      /* the next entry; all of its 32 bytes are written: no line is read for it */
    if (__builtin_expect(!(ta_cnt[TA_TR] & (TA_CHUNK - 1)), 0) && !ta_avail(TA_TR, 1)) return NULL;
    uint32_t *const d = ta_alloc(TA_TR);
#ifdef __sh__
    register uint32_t z __asm__("r0") = 0;
    __asm__ __volatile__("movca.l %1,@%2" : "=m"(*(uint32_t (*)[8])d) : "z"(z), "r"(d));
#endif
    return d;
}
static int tc_head(void) {
    if (!tc_need) return 1;
    uint32_t *const d = tc_put();
    if (!d) return 0;
    memcpy(d, tc_hdr, 32); tc_need = 0;
    return 1;
}
static uint32_t tc_mix(const uint32_t c[4], float s, float t) {
    uint32_t r = 0;
    for (int k = 0; k < 32; k += 8) {
        const float a = (float)(int)(c[0] >> k & 255), b = (float)(int)(c[1] >> k & 255), e = (float)(int)(c[2] >> k & 255), f = (float)(int)(c[3] >> k & 255);
        const float l = a + (b - a) * t, m = e + (f - e) * t;
        r |= (uint32_t)(int)(l + (m - l) * s + 0.5f) << k;
    }
    return r;
}
/* the strip in[0..n) as it is, at depth z */
static int tc_copy(const uint32_t (*in)[8], uint32_t n, uint32_t z) {
    if (!tc_head()) return 0;
    for (uint32_t i = 0; i < n; i++) { uint32_t *const d = tc_put(); if (!d) return 0; memcpy(d, in[i], 32); d[3] = z; }
    return 1;
}
/* cells m[] of a quad (vertices 0, 1: its left edge, 2, 3: its right one), one strip for a run of cells, equal rows together */
static int tc_quad(const uint32_t (*in)[8], const uint16_t *m, uint32_t z) {
    float f[4][5]; uint32_t c[4];
    for (int i = 0; i < 4; i++) { memcpy(f[i], &in[i][1], 20); c[i] = in[i][6]; }
    const float x0 = f[0][0], x1 = f[2][0], y0 = f[0][1], y1 = f[1][1], u0 = f[0][3] * 16.0f, u1 = f[2][3] * 16.0f, v0 = f[0][4] * 16.0f, v1 = f[1][4] * 16.0f;
    const float ul = u0 < u1 ? u0 : u1, uh = u0 < u1 ? u1 : u0, vl = v0 < v1 ? v0 : v1, vh = v0 < v1 ? v1 : v0, iu = 1.0f / (u1 - u0), iv = 1.0f / (v1 - v0);
    const int one = c[0] == c[1] && c[0] == c[2] && c[0] == c[3];
    for (int r = 0; r < 16;) {
        int e = r + 1; while (e < 16 && m[e] == m[r]) e++;
        const float a = (float)r > vl ? (float)r : vl, b = (float)e < vh ? (float)e : vh;
        uint32_t w = m[r]; r = e;
        if (!w || a >= b) continue;
        const float ta = a == v0 ? 0.0f : a == v1 ? 1.0f : (a - v0) * iv, tb = b == v0 ? 0.0f : b == v1 ? 1.0f : (b - v0) * iv;
        const float Y[2] = { ta == 1.0f ? y1 : y0 + (y1 - y0) * ta, tb == 1.0f ? y1 : y0 + (y1 - y0) * tb }, V[2] = { a * 0.0625f, b * 0.0625f };
        for (int k = 0; w; ) {
            while (!(w & 1)) { w >>= 1; k++; }
            const int k0 = k; while (w & 1) { w >>= 1; k++; }
            const float g = (float)k0 > ul ? (float)k0 : ul, h = (float)k < uh ? (float)k : uh;
            if (g >= h) continue;
            const float sa = g == u0 ? 0.0f : g == u1 ? 1.0f : (g - u0) * iu, sb = h == u0 ? 0.0f : h == u1 ? 1.0f : (h - u0) * iu;
            if (!tc_head()) return 0;
            const float X[2] = { sa == 1.0f ? x1 : x0 + (x1 - x0) * sa, sb == 1.0f ? x1 : x0 + (x1 - x0) * sb }, U[2] = { g * 0.0625f, h * 0.0625f };
            for (int i = 0; i < 4; i++) {
                uint32_t *const d = tc_put(); if (!d) return 0;
                float *const o = (float *)(void *)d;
                d[0] = in[i][0]; o[1] = X[i >> 1]; o[2] = Y[i & 1]; d[3] = z; o[4] = U[i >> 1]; o[5] = V[i & 1];
                d[6] = one ? c[0] : tc_mix(c, i & 2 ? sb : sa, i & 1 ? tb : ta); d[7] = in[i][7];
            }
        }
    }
    return 1;
}
static uint32_t tc_tail;                                    /* first entry of what is copied as it is: from another clip state on (the perf line) */
/* Those entries. how 0: only looks. */
static int tc_rest(uint32_t s, uint32_t e, int how) {
    for (; s < e; s++) {
        const uint32_t *const p = ta_entry(TA_TR, s), f = p[1] >> 29;
        const int hd = p[0] >> 29 == 4 && f != PVR_DEPTHCMP_NEVER;
        if (hd && ((f != PVR_DEPTHCMP_ALWAYS && f != PVR_DEPTHCMP_GEQUAL) || !(p[1] >> 26 & 1))) return 0;
        if (!how) continue;
        uint32_t *const d = tc_put(); if (!d) return 0;
        memcpy(d, p, 32);
        if (hd) d[1] |= 7u << 29;           /* above the cells' depths; nothing else wrote any */
    }
    return 1;
}
/* The runs [s, e) of the TR list. how 0: only looks, 0 = not a scene for this; 1: writes the opaque cells, 2: the rest. */
static int tc_runs(uint32_t s, uint32_t e, int how) {
    uint32_t h[8] = { 0 }, n = 0, k = 0, in[4][8]; const tc_mask_t *m = NULL; int fades = 0, op = 0, never = 0;
    for (; s < e; s++) {
        const uint32_t *const p = ta_entry(TA_TR, s), t = p[0] >> 29;
        if (t == 1) {
            if (n) return 0;
            if (tl.clipped && !memcmp(&p[4], &tl.clip[4], 16)) continue;
            if (!how) tc_tail = s;
            break;
        }
        if (t == 4) {
            const uint32_t f = p[1] >> 29;
            if (n) return 0;
            if (((p[0] >> 16 & 3) != 0) != (tl.end != 0)) { if (!how) tc_tail = s; break; }
            if (++k > TC_RUNS) return 0;
            never = f == PVR_DEPTHCMP_NEVER;
            if (!never && ((f != PVR_DEPTHCMP_ALWAYS && f != PVR_DEPTHCMP_GEQUAL) || !(p[1] >> 26 & 1))) return 0;
            if (!how) continue;
            memcpy(h, p, 32); memcpy(tc_hdr, p, 32); tc_need = 1;
            m = (h[0] & 8) && !(h[0] & 5) ? tc_find(h[3]) : NULL;       /* (no 16-bit coordinates, no offset colour) */
            fades = tv_fades(h);
            op = m && h[2] >> 26 == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) && (h[2] >> 6 & 1);
            if (!never) tc_hdr[1] = (h[1] & 0x1FFFFFFFu) | (uint32_t)PVR_DEPTHCMP_GEQUAL << 29;
            if (how == 1) {
                tc_hdr[0] &= ~(7u << 24); tc_hdr[1] &= ~(1u << 26);
                tc_hdr[2] = (h[2] & 0x03EFFFFFu) | (uint32_t)(PVR_BLEND_ONE << 3 | PVR_BLEND_ZERO) << 26;
            }
            continue;
        }
        if (t != 7 || !k) return 0;
        if (!how) {                         /* depth 1 or a little less; strips are quads */
            if (++n > 4 || (!never && (p[3] < 0x3F700000u || p[3] > 0x3F800000u))) return 0;
            if (p[0] >> 28 & 1) n = 0;
            continue;
        }
        memcpy(in[n++], p, 32);
        if (!(p[0] >> 28 & 1)) continue;
        const uint32_t nv = n; n = 0;
        uint32_t aor = 0, aand = ~0u;
        for (uint32_t i = 0; i < nv; i++) { aor |= in[i][6]; aand &= in[i][6]; }
        if (never && !(h[0] & 8)) { if (how == 2 && !tc_copy((const uint32_t (*)[8])in, nv, in[0][3])) return 0; continue; }     /* ta_none: stands before a clip change */
        if (never || (fades && !(aor >> 24))) continue;
        const int q = m && nv == 4 && in[0][1] == in[1][1] && in[2][1] == in[3][1] && in[0][2] == in[2][2] && in[1][2] == in[3][2] &&
                      in[0][4] == in[1][4] && in[2][4] == in[3][4] && in[0][5] == in[2][5] && in[1][5] == in[3][5] && in[0][4] != in[2][4] && in[0][5] != in[1][5];
        float g[4]; memcpy(&g[0], &in[0][4], 8); memcpy(&g[2], &in[3][4], 8);
        const int in01 = g[0] >= 0 && g[0] <= 1.0f && g[1] >= 0 && g[1] <= 1.0f && g[2] >= 0 && g[2] <= 1.0f && g[3] >= 0 && g[3] <= 1.0f;
        const int full = op && aand >> 24 >= 254;
        if (how == 1) { if (q && in01 && full && !tc_quad((const uint32_t (*)[8])in, m->op, TC_Z(k))) return 0; continue; }
        if (!q || !in01) { if (!tc_copy((const uint32_t (*)[8])in, nv, TC_Z(k))) return 0; continue; }
        uint16_t w[16];
        for (int i = 0; i < 16; i++) w[i] = full ? m->any[i] & ~m->op[i] : m->any[i];
        if (!tc_quad((const uint32_t (*)[8])in, w, TC_Z(k))) return 0;
    }
    return n == 0 && k;
}
/* After tz_lead (tl). 1: tl is now the lead and the opaque cells, seg the rest */
static int title_cells(ta_seg_t *seg, int nseg) {
    int k = -1;
    for (int i = 0; i < nseg; i++) if (seg[i].e[TA_TR] > seg[i].s[TA_TR]) {
        if (k < 0) k = i; else if (!tc_rest(seg[i].s[TA_TR], seg[i].e[TA_TR], 0)) return 0;     /* further segments (the perf line): copied as they are */
    }
    if (k < 0 || !tl.n || k != tl.si) return 0;
    const uint32_t s = tl.s + tl.n, end = seg[k].e[TA_TR], a = ta_cnt[TA_TR];
    tc_tail = end;
    if (!tc_runs(s, end, 0) || !tc_rest(tc_tail, end, 0)) return 0;
    const uint32_t e = tc_tail;
    for (uint32_t i = 0; i < tl.n; i++) {   /* the lead: behind (below) every cell */
        uint32_t *const d = tc_put(); if (!d) goto full;
        memcpy(d, ta_entry(TA_TR, tl.s + i), 32);
        if (d[0] >> 29 == 4 && d[1] >> 29 != PVR_DEPTHCMP_NEVER) d[1] = (d[1] & 0x1FFFFFFFu) | (uint32_t)PVR_DEPTHCMP_GEQUAL << 29;
    }
    if (!tc_runs(s, e, 1)) goto full;
    const uint32_t b = ta_cnt[TA_TR];
    if (!tc_runs(s, e, 2) || !tc_rest(e, end, 1) || ta_cnt[TA_TR] == b) goto full;
    for (int i = k + 1; i < nseg; i++) if (seg[i].e[TA_TR] > seg[i].s[TA_TR] && !tc_rest(seg[i].s[TA_TR], seg[i].e[TA_TR], 1)) goto full;
    for (int i = k + 1; i < nseg; i++) seg[i].s[TA_TR] = seg[i].e[TA_TR];
    tl.s = a; tl.n = b - a;
    seg[k].s[TA_TR] = a; seg[k].e[TA_TR] = ta_cnt[TA_TR];
    tz_max = INT32_MAX; tz_done |= 1u << TA_TR;     /* the tests stay, and what shows nothing is out: nothing for tz_pass to find */
    return 1;
full:
    ta_cut(TA_TR, a);
    return 0;
}
