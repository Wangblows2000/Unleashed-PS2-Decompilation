/* pvr_fill.c: estimated PVR2 (CLX2) render time of one captured picture, per scene and per list. Host tool.
 *   cc -O2 -o build-input/pvr_fill tools/prof/pvr_fill.c -lm && build-input/pvr_fill [-t N] [-p PREFIX] [-c 0|1] FILE.tad...
 * Input: NAME.tad of a Flycast core with tools/flycast/0007-ta-dump.patch (pads: tests/pvr/fill_pads.sh): the TA data and
 * PVR registers of every scene of a picture + VRAM. No emulator time is used: every tile is rasterised here and counted.
 * -p writes PREFIX<scene>.ppm, each scene as this tool sees it (nearest texel, no fog): a check that the TA data was understood.
 * (A scene that samples a render target is black: the core keeps those outside VRAM.)
 * -c 0 / -c 1: a scene that starts with a copy of the target (a mid-frame cut, gs_pvr.c batch_flush) goes on from the colours of
 * the scene before it; -c 1 also from its depth, as on the GS. Pixels that differ between the two PPMs are the cut's fault.
 *
 * Under a picture: ms, pixels and layers by kind of draw. A tile's time goes to the side (ISP or TSP) that is the longer one there, by each
 * draw's part of it. "covered": pixels shaded that a later draw of the scene replaces; "no change": blended pixels that leave the RGB565 colour as it was.
 * "PAS1" in a file: a further pass of the scene (TA_LIST_CONT), over the same depth and colours; the tile is written out once.
 *
 * Constants. [D] documented, [V] vendor / press figure, [G] guess (no public measurement found); "worst" uses the 2nd value.
 *  clock        100 MHz [D: Dreamcast system architecture, KOS dc/pvr.h]. VRAM 64 bit x 100 MHz = 8 bytes/clock peak [D].
 *  ISP          32 depths (one tile row) per clock [D/V]; 14 clocks of set-up per triangle [V: "14 cycles/polygon",
 *               7 M triangles/s]. A triangle in a tile: max(14, rows of its box) (est), 14 + 32 (worst) [G: overlap].
 *               Every triangle is tested in every tile of its box, hidden or not [D].
 *  fetch        object: 10 clocks latency [G] + (12 + vertices x 28) / 8 [D: parameter format, no compression].
 *  TSP          1 pixel per clock, bilinear included; trilinear 2 passes [D]. Opaque: the visible pixels only;
 *               punch-through: front to back until a texel passes; translucent: every layer that passes the depth test,
 *               one ISP pass (this port presorts: region array bit 29; with autosort: x the deepest pixel of the tile) [D].
 *               Set-up of a visible triangle in a tile: 16 clocks [G].
 *  textures     64-bit words missed in a small LRU cache: 32 words (est), 8 (worst) [G]; 1 clock per word [D], + 6 (est) /
 *               8 (worst) clocks when the 2 KiB SDRAM row changes [G]. VQ: index word + codebook word. Runs of pixels cost
 *               max(pixels, fetch) (est: the CLX2 has latency buffering [V]) or pixels + fetch (worst).
 *  tile         48 clocks [G] + write-out 32 x 32 x 2 bytes / 8 = 256 clocks [D].
 *  total        est: per tile max(ISP side, TSP side) + tile (the two halves are pipelined [D]); worst: their sum. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MHZ 100e3            /* clocks per ms */
#define SETUP 14
#define TSPSET 16
#define OBJLAT 10
#define TILEOVH 48
typedef struct { float x, y, z, u, v; uint32_t c, o; } vtx_t;
typedef struct { uint32_t pcw, isp, tsp, tcw; int kind; int list, clip[4], ntri; double ispc, tspc, tspw; long px, cov, a0, a255, amid, npass; long noeff; } draw_t;
typedef struct { int d, obj; vtx_t v[3]; float x0, y0, x1, y1; } tri_t;
typedef struct { int d, n; float x0, y0, x1, y1; } obj_t;
static uint8_t *vram; static uint32_t vram_n;
static const uint32_t *reg;
static uint32_t R(uint32_t a) { return reg[a >> 2]; }
static draw_t *dr; static int nd, cd; static tri_t *tr; static int nt, ct; static obj_t *ob; static int no, co;
static int topn = 10, carry = -1; static const char *ppm;
enum { K_BG, K_OP, K_PT, K_FULL, K_LATE, K_TR, K_COPY, K_TILE, K_N };
static const char *const kname[K_N] = { "background", "opaque", "punch-through", "full-screen quads", "opaque in TR", "translucent", "display copy", "tile overhead" };
static struct { double ms, isp, tsp; long px, cov, gone, ne; } kd[K_N]; static double kI[K_N], kT[K_N];
static float kz[640 * 512]; static uint32_t kc[640 * 512];   /* -c: depth and colour the last scene left */

static uint32_t vr32(uint32_t a) {   /* 32-bit area address -> the capture's 64-bit area layout (the two 4 MiB banks interleave) */
    const uint32_t bank = a >> 22 & 1, o = (a & 0x3FFFFC) * 2 + bank * 4; uint32_t v; memcpy(&v, vram + (o & (vram_n - 1)), 4); return v;
}
/* ---- textures ---- */
static uint32_t morton(uint32_t u, uint32_t v, uint32_t w, uint32_t h) {
    uint32_t m = w < h ? w : h, r = 0; int b = 0;
    for (uint32_t k = 1; k < m; k <<= 1, b++) r |= ((v & k) ? 1u << (2 * b) : 0) | ((u & k) ? 2u << (2 * b) : 0);
    return r | ((w > h ? u >> b : v >> b) << (2 * b));
}
typedef struct { uint32_t w, h, base, fmt, vq, lin, stride, pal; int filt, mip; } tex_t;
static tex_t tex_of(const draw_t *d) {
    tex_t t; t.w = 8u << ((d->tsp >> 3) & 7); t.h = 8u << (d->tsp & 7); t.fmt = (d->tcw >> 27) & 7; t.vq = (d->tcw >> 30) & 1;
    const int pal = t.fmt == 5 || t.fmt == 6;
    t.lin = !pal && ((d->tcw >> 26) & 1); t.stride = t.w; if (t.lin && ((d->tcw >> 25) & 1)) t.stride = (R(0xE4) & 31) * 32;
    t.pal = pal ? (d->tcw >> 21) & 63 : 0; t.base = (d->tcw & 0x1FFFFF) << 3; t.filt = (d->tsp >> 13) & 3; t.mip = d->tcw >> 31;
    if (t.mip) {   /* skip the smaller levels: size of the chain before the top level */
        uint32_t n = 0; for (uint32_t k = 1; k < t.w; k <<= 1) n += k * k;
        t.base += t.vq ? 0 : t.fmt == 5 ? (n + 3) / 2 : t.fmt == 6 ? n + 3 : (n + 3) * 2;
    }
    return t;
}
static uint32_t wrapc(int c, uint32_t n, int clamp, int flip) {
    if (clamp) return c < 0 ? 0 : c >= (int)n ? n - 1 : (uint32_t)c;
    if (flip) { uint32_t k = (uint32_t)c & (2 * n - 1); return k >= n ? 2 * n - 1 - k : k; }
    return (uint32_t)c & (n - 1);
}
/* byte addresses touched by one texel: a[0], and a[1] (codebook) for VQ; returns the count */
static int texaddr(const tex_t *t, uint32_t u, uint32_t v, uint32_t *a) {
    if (t->vq) {
        uint32_t i = t->lin ? (v / 2 * (t->stride / 2) + u / 2) : morton(u / 2, v / 2, t->w / 2, t->h / 2);
        a[0] = t->base + 2048 + i;
        a[1] = t->base + vram[a[0] & (vram_n - 1)] * 8u + (((u & 1) << 1) | (v & 1)) * 2; return 2;
    }
    uint32_t i = t->lin ? v * t->stride + u : morton(u, v, t->w, t->h);
    a[0] = t->base + (t->fmt == 5 ? i / 2 : t->fmt == 6 ? i : i * 2);
    if (t->fmt == 5) a[1] = i & 1;
    return 1;
}
static uint32_t texel(const tex_t *t, uint32_t u, uint32_t v) {   /* ARGB8888 */
    uint32_t a[2], n = texaddr(t, u, v, a), p = a[n - 1] & (vram_n - 1);
    if (t->fmt == 5 || t->fmt == 6) {
        uint32_t i = vram[a[0] & (vram_n - 1)];
        if (t->fmt == 5) i = ((a[1] ? i >> 4 : i) & 15) + t->pal * 16; else i += (t->pal >> 4) * 256;
        uint32_t c = R(0x1000 + 4 * i), f = R(0x108) & 3;
        if (f == 3) return c;
        if (f == 1) return 0xFF000000u | (c >> 11 & 31) << 19 | (c >> 5 & 63) << 10 | (c & 31) << 3;
        if (f == 0) return (c & 0x8000 ? 0xFF000000u : 0) | (c >> 10 & 31) << 19 | (c >> 5 & 31) << 11 | (c & 31) << 3;
        return (c >> 12) * 0x11000000u | (c >> 8 & 15) * 0x110000u | (c >> 4 & 15) * 0x1100u | (c & 15) * 0x11u;
    }
    uint32_t c = vram[p & ~1u] | vram[p | 1] << 8;
    if (t->fmt == 1) return 0xFF000000u | (c >> 11 & 31) << 19 | (c >> 5 & 63) << 10 | (c & 31) << 3;
    if (t->fmt == 0) return (c & 0x8000 ? 0xFF000000u : 0) | (c >> 10 & 31) << 19 | (c >> 5 & 31) << 11 | (c & 31) << 3;
    if (t->fmt == 2) return (c >> 12) * 0x11000000u | (c >> 8 & 15) * 0x110000u | (c >> 4 & 15) * 0x1100u | (c & 15) * 0x11u;
    return 0xFF808080u;
}
/* ---- texture cache: [0] est, [1] worst ---- */
static struct { uint32_t tag[32]; uint32_t age[32]; uint32_t now, row; int n, pen; } tc[2];
static double tc_get(int k, uint32_t addr) {
    const uint32_t w = addr >> 3; int o = 0; tc[k].now++;
    for (int i = 0; i < tc[k].n; i++) { if (tc[k].tag[i] == w + 1) { tc[k].age[i] = tc[k].now; return 0; } if (tc[k].age[i] < tc[k].age[o]) o = i; }
    tc[k].tag[o] = w + 1; tc[k].age[o] = tc[k].now;
    const uint32_t r = addr >> 11; double c = 1; if (r != tc[k].row) { c += tc[k].pen; tc[k].row = r; }
    return c;
}
/* ---- parse ---- */
static void parse(const uint32_t *p, uint32_t n) {
    int cur = -1, sn = 0, clip[4] = { 0, 0, 1 << 20, 1 << 20 }, objn = 0; vtx_t s[3]; int list = 0, warned = 0;
    nd = nt = no = 0;
    for (const uint32_t *e = p + n / 4; p + 8 <= e; p += 8) {
        const uint32_t t = p[0] >> 29;
        if (t == 0) { cur = -1; continue; }
        if (t == 1) { clip[0] = (p[4] & 63) * 32; clip[1] = (p[5] & 15) * 32; clip[2] = (p[6] & 63) * 32 + 32; clip[3] = (p[7] & 15) * 32 + 32; continue; }
        if (t == 4 || t == 5) {
            if (nd == cd) dr = realloc(dr, sizeof *dr * (size_t)(cd = cd ? cd * 2 : 1024));
            draw_t *d = &dr[nd]; memset(d, 0, sizeof *d); d->pcw = p[0]; d->isp = p[1]; d->tsp = p[2]; d->tcw = p[3];
            d->list = list = (int)(p[0] >> 24 & 7); int m = p[0] >> 16 & 3;
            d->clip[0] = d->clip[1] = 0; d->clip[2] = d->clip[3] = 1 << 20; if (m == 2) memcpy(d->clip, clip, sizeof clip);
            if ((p[0] & 0x30) && p[8] >> 29 == 7 && !warned++) fprintf(stderr, "vertex colour type %u not handled\n", p[0] >> 4 & 3);
            cur = nd++; sn = 0; objn = 0; if (t == 5) { fprintf(stderr, "sprite header not handled\n"); cur = -1; } continue;
        }
        if (t != 7 || cur < 0) continue;
        vtx_t v; memcpy(&v, p + 1, 28);
        if (!(dr[cur].pcw & 8)) v.u = v.v = 0;
        if (sn >= 2) {
            if (nt == ct) tr = realloc(tr, sizeof *tr * (size_t)(ct = ct ? ct * 2 : 4096));
            tri_t *T = &tr[nt]; T->d = cur; T->v[0] = s[0]; T->v[1] = s[1]; T->v[2] = v;
            const float ax = s[1].x - s[0].x, ay = s[1].y - s[0].y, bx = v.x - s[0].x, by = v.y - s[0].y, det = ax * by - ay * bx;
            const uint32_t cm = dr[cur].isp >> 27 & 3;
            T->x0 = fminf(fminf(s[0].x, s[1].x), v.x); T->x1 = fmaxf(fmaxf(s[0].x, s[1].x), v.x);
            T->y0 = fminf(fminf(s[0].y, s[1].y), v.y); T->y1 = fmaxf(fmaxf(s[0].y, s[1].y), v.y);
            if (objn == 0 || objn == 6) {
                if (no == co) ob = realloc(ob, sizeof *ob * (size_t)(co = co ? co * 2 : 4096));
                obj_t *O = &ob[no++]; O->d = cur; O->n = 0; O->x0 = T->x0; O->x1 = T->x1; O->y0 = T->y0; O->y1 = T->y1; objn = 0;
            }
            obj_t *O = &ob[no - 1]; objn++; O->n++; T->obj = no - 1;
            O->x0 = fminf(O->x0, T->x0); O->x1 = fmaxf(O->x1, T->x1); O->y0 = fminf(O->y0, T->y0); O->y1 = fmaxf(O->y1, T->y1);
            dr[cur].ntri++;
            /* zero area, or culled by winding (modes 2 / 3: det < 0 / > 0, the odd triangles of a strip mirrored): still in the object, never a pixel */
            if (det != 0 && isfinite(det) && (cm < 2 || (det > 0) == (sn & 1 ? cm == 3 : cm == 2))) nt++;
            s[0] = s[1]; s[1] = v;
        } else s[sn] = v;
        sn++;
        if (p[0] >> 28 & 1) { sn = 0; objn = 0; }
    }
    (void)list;
}
/* ---- raster ---- */
typedef struct { double a, b, c; } pl_t;                     /* value = a + b x + c y */
static pl_t plane(const tri_t *t, double f0, double f1, double f2) {
    const double x1 = t->v[1].x - t->v[0].x, y1 = t->v[1].y - t->v[0].y, x2 = t->v[2].x - t->v[0].x, y2 = t->v[2].y - t->v[0].y, d = x1 * y2 - y1 * x2;
    pl_t p; p.b = ((f1 - f0) * y2 - (f2 - f0) * y1) / d; p.c = ((f2 - f0) * x1 - (f1 - f0) * x2) / d; p.a = f0 - p.b * t->v[0].x - p.c * t->v[0].y; return p;
}
#define EV(p, X, Y) ((p).a + (p).b * (X) + (p).c * (Y))
static uint32_t mask_row(const tri_t *t, int tx, double y) {   /* pixels of the tile row inside the triangle (centres) */
    const vtx_t *v = t->v; const double A = (double)(v[1].x - v[0].x) * (v[2].y - v[0].y) - (double)(v[1].y - v[0].y) * (v[2].x - v[0].x), s = A > 0 ? 1 : -1;
    uint32_t m = 0;
    for (int x = 0; x < 32; x++) {
        const double X = tx + x + .5; int in = 1;
        for (int i = 0; i < 3 && in; i++) {
            const vtx_t *p = &v[i], *q = &v[(i + 1) % 3]; const double e = s * ((double)(q->x - p->x) * (y - p->y) - (double)(q->y - p->y) * (X - p->x));
            const int tl = s * (q->y - p->y) < 0 || (q->y == p->y && s * (q->x - p->x) > 0); in = e > 0 || (e == 0 && tl);
        }
        m |= (uint32_t)in << x;
    }
    return m;
}
static int zpass(uint32_t f, float z, float b) { switch (f) { case 0: return 0; case 1: return z < b; case 2: return z == b; case 3: return z <= b; case 4: return z > b; case 5: return z != b; case 6: return z >= b; } return 1; }
typedef struct { pl_t z, uz, vz, c[4]; } setup_t;
static setup_t setup(const tri_t *t) {
    setup_t s; const vtx_t *v = t->v; s.z = plane(t, v[0].z, v[1].z, v[2].z);
    s.uz = plane(t, v[0].u * v[0].z, v[1].u * v[1].z, v[2].u * v[2].z); s.vz = plane(t, v[0].v * v[0].z, v[1].v * v[1].z, v[2].v * v[2].z);
    for (int k = 0; k < 4; k++) { const int h = 8 * k; s.c[k] = plane(t, (double)(v[0].c >> h & 255) * v[0].z, (double)(v[1].c >> h & 255) * v[1].z, (double)(v[2].c >> h & 255) * v[2].z); }
    return s;
}
static double run_px, run_f[2];      /* pixels and fetch clocks of the current run (one triangle in one tile) */
static uint32_t shade(const draw_t *d, const tri_t *t, const setup_t *s, double X, double Y, int cost) {   /* -> ARGB of the fragment */
    const double z = EV(s->z, X, Y), iz = z != 0 ? 1 / z : 0; double c[4];
    for (int k = 0; k < 4; k++) { c[k] = EV(s->c[k], X, Y) * iz; c[k] = c[k] < 0 ? 0 : c[k] > 255 ? 255 : c[k]; }
    if (!(d->tsp >> 20 & 1)) c[3] = 255;
    if (cost) run_px += 1;
    if (d->pcw & 8) {
        const tex_t T = tex_of(d); const int cu = d->tsp >> 16 & 1, cv = d->tsp >> 15 & 1, fu = d->tsp >> 18 & 1, fv = d->tsp >> 17 & 1;
        const double u = EV(s->uz, X, Y) * iz * T.w, v = EV(s->vz, X, Y) * iz * T.h;
        const uint32_t x = texel(&T, wrapc((int)floor(u), T.w, cu, fu), wrapc((int)floor(v), T.h, cv, fv));
        if (cost) {
            const int u0 = (int)floor(u - .5), v0 = (int)floor(v - .5), q = T.filt ? 2 : 1; uint32_t a[2];
            for (int j = 0; j < q; j++) for (int i = 0; i < q; i++) {
                int n = texaddr(&T, wrapc((T.filt ? u0 : (int)floor(u)) + i, T.w, cu, fu), wrapc((T.filt ? v0 : (int)floor(v)) + j, T.h, cv, fv), a);
                for (int k = 0; k < n; k++) for (int m = 0; m < 2; m++) run_f[m] += tc_get(m, a[k] & (vram_n - 1));
            }
            if (T.filt >= 2) run_px += 1;
        }
        const double ta = d->tsp >> 19 & 1 ? 255 : x >> 24; const int env = d->tsp >> 6 & 3;
        for (int k = 0; k < 3; k++) { const double xc = x >> (8 * k) & 255; c[k] = env == 0 ? xc : env == 2 ? xc * ta / 255 + c[k] * (1 - ta / 255) : c[k] * xc / 255; }
        c[3] = env < 2 ? ta : env == 2 ? c[3] : c[3] * ta / 255;
    }
    (void)t;
    return (uint32_t)(c[3] + .5) << 24 | (uint32_t)(c[2] + .5) << 16 | (uint32_t)(c[1] + .5) << 8 | (uint32_t)(c[0] + .5);
}
static void run_end(draw_t *d, double *te, double *tw) {
    const double e = fmax(fmax(run_px, run_f[0]), TSPSET), w = run_px + run_f[1] + TSPSET; d->tspc += e; d->tspw += w; kT[d->kind] += e; *te += e; *tw += w; run_px = run_f[0] = run_f[1] = 0;
}
static double bf(uint32_t m, double s, double d, double sa, double da, int src) { switch (m) { case 0: return 0; case 1: return 1; case 2: return src ? d : s; case 3: return 1 - (src ? d : s); case 4: return sa; case 5: return 1 - sa; case 6: return da; } return 1 - da; }
typedef struct { double l[3][2], tile; double est, worst; long px[3], cov[3], tri[3], objt; int draws[3]; int maxl; } scn_t;

static int LI(int l) { return l == 4 ? 1 : l == 2 ? 2 : 0; }
static scn_t scene(int si, const char *name, int pas, int more) {   /* pas: a further pass over the last one; more: another follows */
    scn_t S; memset(&S, 0, sizeof S);
    const int rtt = R(0x60) >> 24 & 1; int W = (int)(R(0x68) >> 16 & 0x7FF) + 1, H = (int)(R(0x6C) >> 16 & 0x3FF) + 1;
    const int gw = ((int)(R(0x13C) & 63) + 1) * 32, gh = ((int)(R(0x13C) >> 16 & 15) + 1) * 32; if (W > gw) W = gw; if (H > gh) H = gh;
    const int TW = gw / 32, TH = gh / 32, presort = R(0x7C) >> 21 & 1 ? vr32((R(0x2C) & 0x7FFFFC) + 24) >> 29 & 1 /* 6-word entries; the first is KOS's dummy tile */ : R(0x98) & 1; float zb[1024]; int own[1024]; uint32_t col[1024];
    uint32_t *fb = ppm ? calloc((size_t)(gw * gh), 4) : NULL; setup_t *su = malloc(sizeof *su * (size_t)(nt + 1)); int *tl = malloc(sizeof(int) * (size_t)(nt + 1));
    for (int i = 0; i < nt; i++) su[i] = setup(&tr[i]);
    /* the copy (gs_pvr.c emit_bg): first draw of the opaque list (which another list may precede), depth always, not written, stride texture */
    int bg = 0; while (bg < nd && (LI(dr[bg].list) != 0 || !dr[bg].ntri || dr[bg].isp >> 29 == 0)) bg++;   /* (emit_none's strip has the test NEVER) */
    const int go = !pas && carry >= 0 && si && bg < nd && gw <= 640 && gh <= 512 && dr[bg].isp >> 29 == 7 && dr[bg].isp >> 26 & 1 && dr[bg].pcw & 8 && dr[bg].tcw >> 25 & 1;
    for (int i = 0; i < nd; i++) { S.draws[LI(dr[i].list)]++; S.tri[LI(dr[i].list)] += dr[i].ntri; }
    float *ar = calloc((size_t)nd + 1, sizeof *ar);
    for (int i = 0; i < nt; i++) { const vtx_t *v = tr[i].v; ar[tr[i].d] += fabsf((v[1].x - v[0].x) * (v[2].y - v[0].y) - (v[1].y - v[0].y) * (v[2].x - v[0].x)) / 2; }
    for (int i = 0; i < nd; i++) { const int l = LI(dr[i].list), rep = dr[i].tsp >> 26 == (1 << 3 | 0);
        dr[i].kind = !rtt ? K_COPY : l == 0 ? (!pas && i == bg && dr[i].isp >> 29 == 7 ? K_BG : K_OP) : l == 1 ? K_PT : dr[i].ntri <= 40 && ar[i] >= .5f * (float)(W * H) ? K_FULL : rep ? K_LATE : K_TR; }
    free(ar);
    for (int ty = 0; ty < TH; ty++) for (int tx = 0; tx < TW; tx++) {
        static unsigned short kc_[1024][K_N]; memset(kc_, 0, sizeof kc_); memset(kI, 0, sizeof kI); memset(kT, 0, sizeof kT);
        const int X0 = tx * 32, Y0 = ty * 32; double li[3][2] = { { 0 } }, lt[3][2] = { { 0 } };
#define HIT(o) ((o)->x1 >= X0 && (o)->x0 < X0 + 32 && (o)->y1 >= Y0 && (o)->y0 < Y0 + 32)
        for (int i = 0; i < no; i++) if (HIT(&ob[i])) {
            draw_t *d = &dr[ob[i].d]; if (X0 < d->clip[0] || Y0 < d->clip[1] || X0 >= d->clip[2] || Y0 >= d->clip[3]) continue;
            const double c = OBJLAT + (12 + (ob[i].n + 2) * 28) / 8.; li[LI(d->list)][0] += c; li[LI(d->list)][1] += c; d->ispc += c; kI[d->kind] += c; S.objt++;
        }
        int n = 0;
        for (int i = 0; i < nt; i++) if (HIT(&tr[i])) {
            draw_t *d = &dr[tr[i].d]; if (X0 < d->clip[0] || Y0 < d->clip[1] || X0 >= d->clip[2] || Y0 >= d->clip[3]) continue;
            tl[n++] = i;
            const double r = fmin(ceil(tr[i].y1), Y0 + 32) - fmax(floor(tr[i].y0), Y0), c = fmax(SETUP, r); li[LI(d->list)][0] += c; li[LI(d->list)][1] += SETUP + 32; d->ispc += c; kI[d->kind] += c;
        }
        for (int i = 0; i < 1024; i++) { const int g = (Y0 + (i >> 5)) * gw + X0 + (i & 31); zb[i] = pas || (go && carry) ? kz[g] : 0; own[i] = -1; col[i] = go || pas ? kc[g] : 0xFF000000u; }
        /* opaque: depth of all, then one shade per pixel */
        for (int k = 0; k < n; k++) { const tri_t *t = &tr[tl[k]]; draw_t *d = &dr[t->d]; if (LI(d->list) != 0 || (go && t->d == bg)) continue;
            for (int y = 0; y < 32; y++) { if (t->y1 < Y0 + y || t->y0 > Y0 + y + 1) continue;
                for (uint32_t m = mask_row(t, X0, Y0 + y + .5); m; m &= m - 1) { const int x = __builtin_ctz(m), q = y * 32 + x; const float z = (float)EV(su[tl[k]].z, X0 + x + .5, Y0 + y + .5);
                    d->cov++; S.cov[0]++; if (zpass(d->isp >> 29, z, zb[q])) { if (!(d->isp >> 26 & 1)) zb[q] = z; own[q] = tl[k]; } } } }
        for (int k = 0; k < n; k++) { const tri_t *t = &tr[tl[k]]; draw_t *d = &dr[t->d]; if (LI(d->list) != 0) continue; int any = 0;
            for (int q = 0; q < 1024; q++) if (own[q] == tl[k]) { if (X0 + (q & 31) >= W || Y0 + (q >> 5) >= H) { /* still shaded: whole tiles */ }
                col[q] = shade(d, t, &su[tl[k]], X0 + (q & 31) + .5, Y0 + (q >> 5) + .5, 1) | 0xFF000000u; d->px++; S.px[0]++; any = 1; kd[d->kind].px++; kc_[q][d->kind]++; }
            if (any) run_end(d, &lt[0][0], &lt[0][1]); }
        /* punch-through: front to back per pixel until the texel passes; approximated in list order with the depth test */
        for (int k = 0; k < n; k++) { const tri_t *t = &tr[tl[k]]; draw_t *d = &dr[t->d]; if (LI(d->list) != 1) continue; int any = 0;
            for (int y = 0; y < 32; y++) for (uint32_t m = mask_row(t, X0, Y0 + y + .5); m; m &= m - 1) { const int x = __builtin_ctz(m), q = y * 32 + x; const float z = (float)EV(su[tl[k]].z, X0 + x + .5, Y0 + y + .5);
                d->cov++; S.cov[1]++; if (!zpass(d->isp >> 29, z, zb[q])) continue;
                const uint32_t c = shade(d, t, &su[tl[k]], X0 + x + .5, Y0 + y + .5, 1); d->px++; S.px[1]++; any = 1; kd[d->kind].px++; if (c >> 24 >= (R(0x11C) & 255)) for (int g = 0; g < K_N; g++) { kd[g].gone += kc_[q][g]; kc_[q][g] = 0; } kc_[q][d->kind]++; if (c >> 24 >= (R(0x11C) & 255)) { zb[q] = z; col[q] = c | 0xFF000000u; d->a255++; } else d->a0++; }
            if (any) run_end(d, &lt[1][0], &lt[1][1]); }
        /* translucent: every layer */
        int lay[1024] = { 0 }, deep = 0;
        for (int k = 0; k < n; k++) { const tri_t *t = &tr[tl[k]]; draw_t *d = &dr[t->d]; if (LI(d->list) != 2) continue; int any = 0; const uint32_t sb = d->tsp >> 29, db = d->tsp >> 26 & 7;
            for (int y = 0; y < 32; y++) for (uint32_t m = mask_row(t, X0, Y0 + y + .5); m; m &= m - 1) { const int x = __builtin_ctz(m), q = y * 32 + x; const float z = (float)EV(su[tl[k]].z, X0 + x + .5, Y0 + y + .5);
                d->cov++; S.cov[2]++; if (!zpass(d->isp >> 29, z, zb[q])) continue; if (!(d->isp >> 26 & 1)) zb[q] = z;
                const uint32_t c = shade(d, t, &su[tl[k]], X0 + x + .5, Y0 + y + .5, 1), o = col[q]; uint32_t r = 0; any = 1; d->px++; S.px[2]++; if (++lay[q] > deep) deep = lay[q];
                if (c >> 24 == 0) d->a0++; else if (c >> 24 >= 254) d->a255++; else d->amid++;
                for (int h = 0; h < 32; h += 8) { const double s = (c >> h & 255) / 255., e = (o >> h & 255) / 255., sa = (c >> 24) / 255., da = (o >> 24) / 255.;
                    double f = s * bf(sb, s, e, sa, da, 1) + e * bf(db, s, e, sa, da, 0); r |= (uint32_t)((f > 1 ? 1 : f) * 255 + .5) << h; }
                kd[d->kind].px++;
                if ((sb == 1 || (sb == 4 && c >> 24 == 255)) && (db == 0 || (db == 5 && c >> 24 == 255))) for (int g = 0; g < K_N; g++) { kd[g].gone += kc_[q][g]; kc_[q][g] = 0; }
                kc_[q][d->kind]++;
                if (((r ^ o) & 0xF8FCF8) == 0) { d->noeff++; kd[d->kind].ne++; }
                col[q] = r; }
            if (any) run_end(d, &lt[2][0], &lt[2][1]); }
        if (deep > S.maxl) S.maxl = deep;
        if (!presort && deep > 1) for (int k = 0; k < 2; k++) li[2][k] *= deep;
        double a = 0, b = 0, c = 0, e = 0;
        for (int l = 0; l < 3; l++) { a += li[l][0]; b += lt[l][0]; c += li[l][1]; e += lt[l][1]; S.l[l][0] += fmax(li[l][0], lt[l][0]) / MHZ; S.l[l][1] += (li[l][1] + lt[l][1]) / MHZ; }
        const double ov = TILEOVH + (more ? 0 : 256);
        S.est += (fmax(a, b) + ov) / MHZ; S.worst += (c + e + ov) / MHZ; S.tile += ov / MHZ; kd[K_TILE].ms += ov / MHZ;
        for (int g = 0; g < K_N; g++) { kd[g].ms += (a >= b ? kI[g] : kT[g]) / MHZ; kd[g].isp += kI[g] / MHZ; kd[g].tsp += kT[g] / MHZ; }
        if ((more || carry >= 0) && gw <= 640 && gh <= 512) for (int q = 0; q < 1024; q++) { const int g = (Y0 + (q >> 5)) * gw + X0 + (q & 31); kz[g] = zb[q]; kc[g] = col[q]; }
        if (fb) for (int q = 0; q < 1024; q++) fb[(Y0 + (q >> 5)) * gw + X0 + (q & 31)] = col[q];
    }
    printf("%-14s %2d %s %3dx%-3d | est %6.2f worst %6.2f ms | OP %5.2f/%5.2f PT %5.2f/%5.2f TR %5.2f/%5.2f tile %4.2f | tris %ld/%ld/%ld objs*tiles %ld | shaded px / screen %.2f/%.2f/%.2f depth-tested %.2f/%.2f/%.2f, deepest TR %d%s\n",
           name, si, rtt ? "rtt" : "fb ", W, H, S.est, S.worst, S.l[0][0], S.l[0][1], S.l[1][0], S.l[1][1], S.l[2][0], S.l[2][1], S.tile, S.tri[0], S.tri[1], S.tri[2], S.objt,
           S.px[0] / (double)(W * H), S.px[1] / (double)(W * H), S.px[2] / (double)(W * H), S.cov[0] / (double)(W * H), S.cov[1] / (double)(W * H), S.cov[2] / (double)(W * H), S.maxl, pas ? " (further pass)" : presort ? go ? " CUT" : "" : " AUTOSORT");
    if (fb) { char pn[512]; snprintf(pn, sizeof pn, "%s%d.ppm", ppm, si); FILE *f = fopen(pn, "wb"); if (!f) { perror(pn); exit(1); } fprintf(f, "P6\n%d %d\n255\n", gw, gh); for (int i = 0; i < gw * gh; i++) { fputc(fb[i] >> 16, f); fputc(fb[i] >> 8, f); fputc(fb[i], f); } fclose(f); free(fb); }
    free(su); free(tl);
    return S;
}
static int cmpd(const void *a, const void *b) { const draw_t *p = &dr[*(const int *)a], *q = &dr[*(const int *)b]; const double x = p->ispc + p->tspc, y = q->ispc + q->tspc; return x < y ? 1 : x > y ? -1 : 0; }
static void top(void) {
    static const char *const L[8] = { "OP", "?", "TR", "?", "PT" }, *const F[8] = { "1555", "565", "4444", "yuv", "bump", "PAL4", "PAL8", "?" };
    int *ix = malloc(sizeof(int) * (size_t)(nd + 1)); for (int i = 0; i < nd; i++) ix[i] = i;
    qsort(ix, (size_t)nd, sizeof(int), cmpd);
    for (int i = 0; i < nd && i < topn; i++) {
        const draw_t *d = &dr[ix[i]]; const tex_t t = tex_of(d); char tx[96] = "untextured";
        if (d->pcw & 8) snprintf(tx, sizeof tx, "%ux%u %s%s%s%s %s @%06x", t.w, t.h, F[t.fmt], t.vq ? " VQ" : "", t.lin ? " linear" : "", t.mip ? " mip" : "", t.filt == 0 ? "point" : t.filt == 1 ? "bilin" : "trilin", t.base);
        printf("   #%-2d draw %4d %s %5d tris isp %5.3f tsp %5.3f (worst %5.3f) ms, %6ld px of %6ld tested, blend %u,%u z%u%s | %s | alpha 0/mid/1: %ld/%ld/%ld, no change %ld\n", i + 1, ix[i], L[d->list], d->ntri, d->ispc / MHZ, d->tspc / MHZ, d->tspw / MHZ, d->px, d->cov,
               d->tsp >> 29, d->tsp >> 26 & 7, d->isp >> 29, d->isp >> 26 & 1 ? "" : "w", tx, d->a0, d->amid, d->a255, d->noeff);
    }
    /* translucent draws that need no blending / draw nothing */
    long f = 0, fp = 0, z = 0, zp = 0, b = 0, bp = 0, ne = 0, np = 0;
    for (int i = 0; i < nd; i++) { const draw_t *d = &dr[i]; if (d->list != 2 || !d->px) continue; const int so = d->tsp >> 26 == (4 << 3 | 5);
        if (so && d->a255 == d->px) { f++; fp += d->px; } else if (so && d->a0 == d->px) { z++; zp += d->px; } else if (so && !d->amid) { b++; bp += d->px; } else if (d->noeff == d->px) { ne++; np += d->px; } }
    printf("   TR that need no blending: all opaque %ld draws %ld px; all transparent %ld / %ld; alpha 0 or 1 only %ld / %ld; other without effect %ld / %ld\n", f, fp, z, zp, b, bp, ne, np);
    free(ix);
}
int main(int argc, char **argv) {
    int a = 1;
    for (; a < argc && argv[a][0] == '-'; a += 2) { if (!strcmp(argv[a], "-t")) topn = atoi(argv[a + 1]); else if (!strcmp(argv[a], "-p")) ppm = argv[a + 1]; else if (!strcmp(argv[a], "-c")) carry = atoi(argv[a + 1]); else { fprintf(stderr, "usage: pvr_fill [-t N] [-p PREFIX] [-c 0|1] FILE.tad...\n"); return 2; } }
    tc[0].n = 32; tc[0].pen = 6; tc[1].n = 8; tc[1].pen = 8;
    for (; a < argc; a++) {
        FILE *f = fopen(argv[a], "rb"); if (!f) { perror(argv[a]); return 1; }
        fseek(f, 0, SEEK_END); long n = ftell(f); rewind(f); uint8_t *b = malloc((size_t)n + 32); if (fread(b, 1, (size_t)n, f) != (size_t)n) return 1; fclose(f);
        long o = 0; vram = NULL; uint32_t k;
        while (o + 8 <= n) { memcpy(&k, b + o + 4, 4); if (!memcmp(b + o, "VRAM", 4)) { vram = b + o + 8; vram_n = k; break; } o += 8 + (b[o] == 'S' ? 0x2000 : 0) + k; }
        if (!vram || o + 8 + (long)vram_n > n) { fprintf(stderr, "%s: truncated\n", argv[a]); free(b); continue; }
        const char *nm = strrchr(argv[a], '/'); nm = nm ? nm + 1 : argv[a]; double te = 0, tw = 0; int si = 0;
        memset(kd, 0, sizeof kd);
        for (o = 0; memcmp(b + o, "VRAM", 4);) {
            const int pas = b[o] == 'P', hd = pas ? 8 : 8 + 0x2000; memcpy(&k, b + o + 4, 4); if (!pas) reg = (const uint32_t *)(b + o + 8);
            parse((const uint32_t *)(b + o + hd), k); o += hd + k;
            scn_t S = scene(si, nm, pas, b[o] == 'P'); if (b[o] != 'P') si++;
            te += S.est; tw += S.worst; if (topn) top();
        }
        printf("%-14s picture: %d scenes, est %.2f ms, worst %.2f ms\n", nm, si, te, tw); 
        for (int g = 0; g < K_N; g++) if (kd[g].ms > 0) printf("   %-18s %6.2f ms (isp %5.2f tsp %5.2f) | %5.2f layers | covered later %5.2f, no change %5.2f\n",
            kname[g], kd[g].ms, kd[g].isp, kd[g].tsp, kd[g].px / 307200., kd[g].gone / 307200., kd[g].ne / 307200.);
        putchar('\n'); free(b);
    }
    return 0;
}
