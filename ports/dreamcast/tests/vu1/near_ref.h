/* near_batch, cut and their helpers of dc_strip.c as they were at 106d1decc (names with ref_): tests/vu1/near_eq.c compares with them.  TEST ONLY */
typedef struct { float x, y, w, u, v; uint32_t c, e[6], o; } ref_cv_t;   /* e: the ref_entry's words 1-3, 6, 7 of a vertex in front (word 0: unused); o: window edges it is ref_beyond */
typedef struct { float x, y, q, s, t; uint32_t c; } ref_pv_t;            /* on the screen: s = u q, t = v q */
AI uint32_t ref_beyond(const float x, const float y) {
    return (uint32_t)(x < S.g[0]) | (uint32_t)(x > S.g[1]) << 1 | (uint32_t)(y < S.g[2]) << 2 | (uint32_t)(y > S.g[3]) << 3;
}
static float ref_fog[2];
AI uint32_t ref_fogc(const float q) {
    float g = ref_fog[0] + ref_fog[1] * q;
    g = g < 0.0f ? 0.0f : g > 255.0f ? 255.0f : g;
    return (255u - (uint32_t)(int32_t)g) << 24 & S.k.fogmask;
}
AI void ref_entry(ref_cv_t *const o) {
    f32a *const f = (f32a *)o->e;
    float q = o->w * o->w;                                        /* 1 / w as the vertex loops make it; w <= 0 is not used */
    __asm__("fsrra %0" : "+f"(q));
    f[1] = o->x * q; f[2] = o->y * q; f[3] = q;
    o->e[4] = (o->c & S.k.cm) | S.k.co; o->e[5] = ref_fogc(q);
    o->o = ref_beyond(f[1], f[2]);
}
AI uint32_t *ref_put(uint32_t *const d, const ref_cv_t *const a) {
    const u32a *const t = (const u32a *)&a->u;
    const uint32_t x = a->e[1], y = a->e[2], q = a->e[3], c = a->e[4], g = a->e[5], u = t[0], v = t[1];
    d[0] = 0xE0000000u; d[1] = x; d[2] = y; d[3] = q; d[4] = u; d[5] = v; d[6] = c; d[7] = g;
    return d + 8;
}
AI uint32_t *ref_putp(uint32_t *const d, const ref_pv_t *const a) {
    f32a *const f = (f32a *)d;
    const float w = 1.0f / a->q;
    d[0] = 0xE0000000u; f[1] = a->x; f[2] = a->y; f[3] = a->q; f[4] = a->s * w; f[5] = a->t * w;
    d[6] = (a->c & S.k.cm) | S.k.co; d[7] = ref_fogc(a->q);
    return d + 8;
}
AI uint32_t ref_mixc(const uint32_t a, const uint32_t b, const float u) {
    const uint32_t i = (uint32_t)(int32_t)(u * 256.0f);
    return (((a >> 8 & 0xFF00FFu) * (256 - i) + (b >> 8 & 0xFF00FFu) * i) & 0xFF00FF00u)
         | (((a & 0xFF00FFu) * (256 - i) + (b & 0xFF00FFu) * i) >> 8 & 0xFF00FFu);
}
static uint32_t ref_most;                /* the most points a polygon had since it was set to 0 */
NI uint32_t *ref_cut(uint32_t *d, const ref_cv_t *const T, const uint32_t f, const uint32_t rev) {   /* the triangle T; rev: drawn the other way round; f: its vertices in front */
    ref_pv_t P[2][20], *a = P[0], *b = P[1];
    uint32_t n = 0, any = 0, all = 15;
    for (int i = 0; i < 3; i++) {
        const int j = i == 2 ? 0 : i + 1;
        const ref_cv_t *A = &T[i], *B = &T[j];
        if (f >> i & 1) {
            const f32a *const e = (const f32a *)A->e;
            ref_pv_t *const o = &a[n++];
            o->x = e[1]; o->y = e[2]; o->q = e[3]; o->s = A->u * e[3]; o->t = A->v * e[3]; o->c = A->c;
            any |= A->o; all &= A->o;
        }
        if ((f >> i ^ f >> j) & 1) {
            if (!(f >> i & 1)) { const ref_cv_t *const h = A; A = B; B = h; }   /* (A in front: the same point for both triangles of an edge) */
            const float u = (A->w - S.r->lo) / (A->w - B->w), q = 1.0f / S.r->lo;
            ref_pv_t *const o = &a[n++];
            o->x = (A->x + (B->x - A->x) * u) * q; o->y = (A->y + (B->y - A->y) * u) * q; o->q = q;
            o->s = (A->u + (B->u - A->u) * u) * q; o->t = (A->v + (B->v - A->v) * u) * q; o->c = ref_mixc(A->c, B->c, u);
            const uint32_t w = ref_beyond(o->x, o->y);
            any |= w; all &= w;
        }
    }
    if (all) return d;                                            /* ref_beyond one edge */
    for (int k = 0; k < 4 && n >= 3; k++) {
        if (!(any >> k & 1)) continue;
        const float g = S.g[k], sg = k & 1 ? -1.0f : 1.0f;
        uint32_t m = 0;
        for (uint32_t i = 0; i < n; i++) {
            const ref_pv_t *A = &a[i], *B = &a[i + 1 == n ? 0 : i + 1];
            float da = ((k & 2 ? A->y : A->x) - g) * sg, db = ((k & 2 ? B->y : B->x) - g) * sg;
            const int ia = da >= 0.0f, ib = db >= 0.0f;
            if (ia) b[m++] = *A;
            if (ia == ib) continue;
            if (!ia) { const ref_pv_t *const h = A; A = B; B = h; const float t = da; da = db; db = t; }
            const float u = da / (da - db);
            ref_pv_t *const o = &b[m++];
            o->x = A->x + (B->x - A->x) * u; o->y = A->y + (B->y - A->y) * u; o->q = A->q + (B->q - A->q) * u;
            o->s = A->s + (B->s - A->s) * u; o->t = A->t + (B->t - A->t) * u; o->c = ref_mixc(A->c, B->c, u);
            if (k & 2) o->y = g; else o->x = g;
        }
        ref_pv_t *const h = a; a = b; b = h; n = m; if (m > ref_most) ref_most = m;
    }
    if (n < 3) return d;
    /* the program's fan from the first point (other diagonals shade otherwise on the PVR), two triangles a strip */
    for (uint32_t i = 1; i + 1 < n; i += 2) {
        d = ref_putp(d, &a[i]);
        d = rev ? ref_putp(ref_putp(d, &a[0]), &a[i + 1]) : ref_putp(ref_putp(d, &a[i + 1]), &a[0]);
        if (i + 2 < n) d = ref_putp(d, &a[i + 2]);
        d[-8] = EOL;
    }
    return d;
}
NI uint32_t ref_near_batch(uint32_t *d, const uint32_t *r, const uint32_t n, const uint32_t starts) {
    static ref_cv_t V[DC_NM1_VMAX] __attribute__((aligned(32)));
    static uint32_t le[8 * DC_NM1_VMAX] __attribute__((aligned(32)));
    const uint32_t lit = S.r->fam & DC_STRIP_LIT, env = S.r->fam & DC_STRIP_ENV, sw = lit ? 6 : 5;
    if (lit) { light(r, le, n); dc_strip_xm(S.M); }
    const uint32_t *const d0 = d;
    const float lo = S.r->lo;
    /* the drawn area (2 pixels more; not known: the clipper's window) in XMTRX's units: a triangle with all three vertices ref_beyond one of its
     * edges shows nothing, also one across the near plane (the edge's plane goes through the eye: no division) */
    const float kx = (S.g[1] - S.g[0]) * (0.5f / GSW), ky = (S.g[3] - S.g[2]) * (0.5f / GSW), ox = S.g[0] - (GSC - GSW) * kx, oy = S.g[2] - (GSC - GSW) * ky;
    const float x0 = S.wk ? (S.win[0] - 2.0f) * kx + ox : S.g[0], x1 = S.wk ? (S.win[1] + 2.0f) * kx + ox : S.g[1];
    const float y0 = S.wk ? (S.win[2] - 2.0f) * ky + oy : S.g[2], y1 = S.wk ? (S.win[3] + 2.0f) * ky + oy : S.g[3];
    uint32_t ft = 0, l = 0, g = 0, t = 0, b = 0;                  /* bit i: vertex i in front of the near plane; ref_beyond the left, right, top, bottom edge */
    const uint32_t *q = r + sw * n;
    for (uint32_t i = n; i--;) {
        ref_cv_t *const o = &V[i];
        q -= sw;
        const f32a *const p = (const f32a *)q;
        register float x __asm__("fr0") = p[1], y __asm__("fr1") = p[2], z __asm__("fr2") = p[3], w __asm__("fr3") = 1.0f;
        __asm__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
        o->x = x; o->y = y; o->w = w;
        ft = ft + ft + (uint32_t)(w > lo);
        l = l + l + (uint32_t)(x0 * w > x); g = g + g + (uint32_t)(x > x1 * w);
        t = t + t + (uint32_t)(y0 * w > y); b = b + b + (uint32_t)(y > y1 * w);
    }
#define ALL3(m) ((m) & (m) >> 1 & (m) >> 2)
    uint32_t dr = ~(ALL3(l) | ALL3(g) | ALL3(t) | ALL3(b)) & (ft | ft >> 1 | ft >> 2) & ((1u << (n - 2)) - 1u);     /* the triangles to draw, by first vertex */
#undef ALL3
    dr &= ~(starts >> 1 | starts >> 2);                           /* (over a strip start: none) */
    if (!dr) return 0;
    uint32_t in = 0;                                              /* in front and inside the clipper's window */
    for (uint32_t m = dr | dr << 1 | dr << 2, i = 0; m; m >>= 1, i++, r += sw) {
        if (!(m & 1)) continue;
        ref_cv_t *const o = &V[i];
        o->u = (float)(int16_t)r[0] * S.k.ua + S.k.ub; o->v = (float)((int32_t)r[0] >> 16) * S.k.va + S.k.vb; o->c = r[4];
        if (lit) o->c = le[8 * i + 6];
        if (env) { const f32a *const e = (const f32a *)&le[8 * i]; o->u = e[4]; o->v = e[5]; }
        if (ft >> i & 1) { ref_entry(o); in |= (uint32_t)!o->o << i; }
    }
    dr |= dr << 1 & dr >> 1 & (in & in >> 1 & in >> 2);           /* one left out between two drawn ones: the strip goes on */
    const uint32_t odd = S.r->cull != PVR_CULLING_SMALL;             /* a strip's odd triangles are wound the other way: kept so */
    uint32_t open = 0, s0 = 0;                                    /* vertices i, i + 1 are the open strip's last two; s0: the strip's first */
    for (uint32_t i = 0; i + 2 < n; i++) {
        if (starts >> (i + 1) & 3) { if (open) d[-8] = EOL; open = 0; s0 = starts >> (i + 1) & 1 ? i + 1 : i + 2; continue; }
        const uint32_t f = ft >> i & 7, swp = odd & (i - s0);
        if (!(dr >> i & 1)) { if (open) d[-8] = EOL; open = 0; continue; }
        if ((in >> i & 7) == 7) {
            if (!open) { if (swp) d = ref_put(d, &V[i]); d = ref_put(ref_put(d, &V[i]), &V[i + 1]); open = 1; }
            d = ref_put(d, &V[i + 2]);
            continue;
        }
        if (open) d[-8] = EOL;
        open = 0;
        d = ref_cut(d, &V[i], f, swp & 1);
    }
    if (open) d[-8] = EOL;
    return (uint32_t)(d - d0) >> 3;
}
/* the bits of S.p's tests, first plane highest */
NI uint32_t ref_tests(const dc_nnmesh_pk_t *const t, float (*const S_p)[5]) {
    const float *p = S_p[0];
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2], R __asm__("fr3") = (float)t->r;
    const float rs = (float)t->rs;
    uint32_t o = 0;
#define P "fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfmov.s @%[p]+,fr8\n\t" \
          "fipr fv0,fv4\n\tfadd fr7,fr8\n\tfcmp/gt fr9,fr8\n\trotcl %[o]\n\t"
    __asm__("fldi0 fr9\n\t" P P P P P P "fmov %[rs],fr3\n\t" P : [p] "+r"(p), [o] "+r"(o), "+f"(R) : "f"(x), "f"(y), "f"(z), [rs] "f"(rs), "m"(*(const float (*)[35])S_p)
            : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "t");
#undef P
    return o;
}
/* the sphere planes before dc_near_p (4b0f4e0f0) */
static struct { float p[7][5], win[4], W[4], gn[2], n, e, gk; } O;
NI void ref_planes(const float *const grid, const float *const win) {
    const float s = grid[3], g0 = grid[0], g1 = grid[1], g2 = grid[2], z = 65536.0f * s;
    const float m0 = fabsf(g0) + z, m1 = fabsf(g1) + z, m2 = fabsf(g2) + z;
    float G[3][4], mag[3];              /* a row's x y z times the step, its value at the grid's origin; its magnitude over the grid */
    for (int i = 0; i < 3; i++) {
        const float *const r = S.r->R[i == 2 ? 3 : i], a = r[0], b = r[1], d = r[2];
        G[i][0] = a * s; G[i][1] = b * s; G[i][2] = d * s; G[i][3] = ((a * g0 + b * g1) + d * g2) + r[3];
        mag[i] = ((fabsf(a) * m0 + fabsf(b) * m1) + fabsf(d) * m2) + fabsf(r[3]);
    }
    const float *const W = G[2];
    O.gk = win ? 0.0f : 1.0e30f;
    for (int i = 0; i < 4; i++) {
        float *const p = O.p[i];
        O.win[i] = win ? win[i] : 0.0f;
        if (!win) { p[0] = p[1] = p[2] = p[3] = 0.0f; p[4] = 1.0f; continue; }
        const float *const A = G[i >> 1], sg = (i & 1) ? 1.0f : -1.0f, e = -sg * win[i];
        const float a = sg * A[0] + e * W[0], b = sg * A[1] + e * W[1], d = sg * A[2] + e * W[2];
        p[0] = a; p[1] = b; p[2] = d; p[3] = root((a * a + b * b) + d * d) * -1.0001f;
        p[4] = (mag[i >> 1] + fabsf(e) * mag[2]) * SLACK - (sg * A[3] + e * W[3]);
        {   /* not beyond this edge: at least -2 r |p| inside it everywhere; the window's edge is (its distance) w further out */
            const float far = GSW + sg * (GSC - win[i]) , f = p[3] * -2.01f / far;
            if (!(far > 1.0f)) O.gk = 1.0e30f; else if (f > O.gk) O.gk = f;
        }
    }
    const float ww = (W[0] * W[0] + W[1] * W[1]) + W[2] * W[2];
    O.n = root(ww) * 1.0001f; O.e = mag[2] * SLACK;
    for (int i = 0; i < 4; i++) O.W[i] = W[i];
    for (int i = 0; i < 3; i++) { O.p[4][i] = -W[i]; O.p[5][i] = W[i]; }
    O.p[4][3] = O.n + O.gk; O.p[5][3] = O.n;
    for (int i = 0; i < 2; i++) {
        const float a = S.r->R[i][0] - GSC * S.r->R[3][0], b = S.r->R[i][1] - GSC * S.r->R[3][1], c = S.r->R[i][2] - GSC * S.r->R[3][2];
        O.gn[i] = (root((a * a + b * b) + c * c) + GSW * root((S.r->R[3][0] * S.r->R[3][0] + S.r->R[3][1] * S.r->R[3][1]) + S.r->R[3][2] * S.r->R[3][2])) * 1.001f;
    }
    float *const p = O.p[6];
    if ((S.r->fam & 7) == DC_STRIP_NC) {   /* rs P - SD_SMALL_PX w(centre) > 0: certainly not small; P: the longer of the x / y rows' parts across w's */
        float P = 0.0f;
        const float iw = ww > 0.0f ? 1.0f / ww : 0.0f;
        for (int i = 0; i < 2; i++) {
            const float *const A = G[i], dt = ((A[0] * W[0] + A[1] * W[1]) + A[2] * W[2]) * iw;
            const float x = A[0] - dt * W[0], y = A[1] - dt * W[1], q = A[2] - dt * W[2], l = (x * x + y * y) + q * q;
            if (l > P) P = l;
        }
        p[0] = -SD_SMALL_PX * W[0]; p[1] = -SD_SMALL_PX * W[1]; p[2] = -SD_SMALL_PX * W[2]; p[3] = root(P) * 0.999f;
        p[4] = SD_SMALL_PX * (W[3] + O.e);
    } else { p[0] = p[1] = p[2] = p[3] = 0.0f; p[4] = -1.0f; }
}
