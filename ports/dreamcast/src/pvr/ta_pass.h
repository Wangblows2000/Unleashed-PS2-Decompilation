/* Edits of a list before it goes to the TA (pvr_ta.c ta_send_list; host test: tests/pvr/test_ta_pass.c). Uses ta_entry(),
 * ta_seg_t and the TA_* constants of pvr_ta.h, nothing of KOS but its depth-compare names. */
/* ---------------- 2D depth ties ----------------
 * The GS compares integer Z exactly: 2D layers drawn at one Z with ZTST GEQUAL and Z write (CSD boxes, text, icons, HUD)
 * always pass against their own earlier pieces. The CLX2 computes the depth of a pixel from a plane set up per triangle
 * with truncated arithmetic on absolute screen coordinates, so a polygon whose vertices all hold one 1/w is stored a few
 * units (2^-20 .. 2^-17 relative) off it, by an amount that differs from triangle to triangle: a later layer of equal (or
 * minimally larger) depth fails GEQUAL in whole triangles of the layer below. Console, Chip talk box: the text, the name
 * tab and the A icon missing in one triangle of the box's middle quad. Flycast interpolates such a depth exactly.
 * Before an OP or TR list goes to the TA, a run (one header and its strips) with test GEQUAL (GREATER) whose strips all have
 * one constant depth at or above (strictly above) everything written before them in the scene gets the test ALWAYS: nothing
 * stored can fail it, so the picture is the GS one, without a tie left to the hardware. Written so far: the background
 * plane (0) and the Z-writing strips in the PVR's order OP, PT, TR (punch-through always writes depth). A list sent
 * before an earlier one is complete (a streamed PT / TR list) stays as it is. Several passes (pvr_ta.h TA_PASS_MAX): the lists of
 * each in that order, over the depth of the passes before.
 * Depths are compared as integers: the order of non-negative floats (a NaN counts as the largest: nothing passes it).
 * A strip of varying depth (3D: z = Q, not taken from the GS Z) counts TZ_ULP float steps lower: near-plane vertices round
 * to a step above the 2D depth of the same GS Z (seen: 0x40D55556 / 0x40D55555), at a vertex or edge only.
 * Cost: every TR entry is read (about 35 cycles each, estimate); an OP / PT list over TZ_SMALL entries (3D) only while
 * depth-writing 2D strips were seen in the last TZ_HOLD scenes, else its depth counts as unknown and nothing changes (the
 * first frame of a box over a 3D scene is left to the hardware).
 * Far entries (pvr_ta.h ta_far): their writer knows each depth to be below TA_FAR_Q. They disqualify their run, whatever they hold, and are not read:
 * written ones count as depth 1. (Until 2026-12-27 only once something at 1 or nearer was written, as the clear is; stage 0x2E's scenes have no such clear,
 * every entry was read, 5.3 ms an update.) In the TR list the run's first strip (its first four vertices,
 * varying depth) is read only while invisible runs wait (tv.n: nothing else of tv_run asks for it; an ALWAYS run that writes depth has zk_on 2), and none is left out where the kept depth takes every strip; their alphas are above 0, all tv_run asks for; one that has a single depth by chance does not count as 2D (TZ_HOLD).
 * In an OP / PT list a header with nothing but one range behind it is passed over as well, once the written depth is at the ranges' bound: neither its
 * test nor its Z write can change anything (a 3D scene's lists are made of such pairs, about 100 an update).
 * In the TR list such a pair is passed over while no invisible run waits, unless its strips wait themselves (blend ZERO,ONE) or are kept over a flush (ALWAYS with
 * Z write): their alphas are above 0 and no other run asks for them; only the written depth goes up to the bound. (Stage 0x4E: 127 pairs an update, about 700 cycles each before.)
 * Nearer ones are in the ranges too, with one bound for a list's (ta_farz): written depth counts up to it from the first range on. It may be too large, never
 * too small: a 2D run between the true depth and the bound keeps its test. */
#ifndef TZ_SMALL
#define TZ_SMALL 256u
#endif
#define TZ_HOLD 64
#define TZ_ULP 4
static int32_t tz_max;                      /* largest depth (float bits) written so far in the open scene */
static uint8_t tz_hold;                     /* scenes left in which large OP / PT lists are read */
static uint8_t tz_done, tz_w[TA_NLISTS];    /* lists completely sent (bits); Z write of a streamed list's current run */
#ifndef DC_NOSTATS
static uint32_t tz_fix, tz_left, tz_scn, tz_rd, tz_sk, tz_bad;   /* .., .., .., entries read, skipped, skipped wrongly */
static __attribute__((noinline)) void tz_far_chk(int l, uint32_t s, uint32_t e) {
    const int32_t m = ta_farz[l] > 0x3F800000 ? ta_farz[l] + TZ_ULP : 0x3F800000;
    for (; s < e; s++) {
        const uint32_t *const p = ta_entry(l, s);
        if (p[0] >> 29 != 4 && (p[0] >> 29 != 7 || (int32_t)p[3] >= m) && ++tz_bad <= 4)   /* (4: ta_pack's copies of the header) */
            printf("PVR-GUARD far entry is none #%lu: list %d entry %lu: %08lx depth %08lx\n", (unsigned long)tz_bad, l, (unsigned long)s, (unsigned long)p[0], (unsigned long)p[3]);
    }
}
#endif
/* ---------------- invisible translucent layers ----------------
 * The PVR shades every translucent layer that passes the depth test, at one pixel per clock: the game's fade / filter quads
 * drawn at alpha 0 in every stage picture (two to four of 512 x 480) cost 2.5 ms each on the console (estimate:
 * tools/prof/pvr_fill.c), and nothing in Flycast. A TR run whose blend leaves the picture as it is (ZERO,ONE; SRCALPHA with
 * ONE / INVSRCALPHA and all vertex alphas 0) gets the depth test NEVER: the ISP drops it, nothing is shaded. One that also
 * writes depth waits in tv.p[] until the end of the list and is dropped if no later drawn run depends on that depth: each has
 * the test ALWAYS (after the tie rule below) or lies, at one constant depth, behind the last rectangle over the whole clip
 * area (tv.cov: hidden with or without the waiting runs, so NEVER too). Any other later test keeps the waiting runs.
 * Particles fade one by one inside a visible run: a strip of vertex alpha 0 in a run that blends so and writes no depth is moved beside
 * the target (TV_ASIDE), where the TA drops it: no pixels, no depth compare, no parameters. */
#define TV_ASIDE (-64.0f)
#define TV_MAX 32
#define TV_NEAR 8192                        /* float steps (2^-10 relative): "below" beyond the PVR's plane error */
static struct { uint32_t *p[TV_MAX], clip[4], cclip[4]; int n, cov; int32_t cz; } tv;   /* cclip, cz: tiles of the last rectangle, least depth left there */
#ifndef DC_NOSTATS
static uint32_t tv_drop, tv_wait, tv_strips;
#endif
static inline void tv_never(uint32_t *h) { h[1] &= ~(7u << 29); DC_STAT(tv_drop++); }
static int tv_rect(const float *q, const uint32_t *c) {   /* the 4-vertex strip q (x, y pairs) covers the pixel centres of the tiles c (x0 y0 x1 y1) */
    const int a = q[0] == q[4] && q[2] == q[6] && q[1] == q[3] && q[5] == q[7], b = q[0] == q[2] && q[4] == q[6] && q[1] == q[5] && q[3] == q[7];
    if (!a && !b) return 0;
    const float x0 = q[0] < q[6] ? q[0] : q[6], x1 = q[0] < q[6] ? q[6] : q[0], y0 = q[1] < q[7] ? q[1] : q[7], y1 = q[1] < q[7] ? q[7] : q[1];
    const float m = 0.25f;                  /* scaled GS coordinates: 511.9999 */
    return x0 <= (float)(c[0] * 32) + m && y0 <= (float)(c[1] * 32) + m && x1 >= (float)(c[2] * 32 + 32) - m && y1 >= (float)(c[3] * 32 + 32) - m;
}
static inline int tv_fades(const uint32_t *h) {        /* a fragment of a strip whose vertex alphas are all 0 leaves the picture as it is */
    const uint32_t t = h[2], s = t >> 29, d = t >> 26 & 7;
    return s == 4 && (d == 5 || d == 1) && (t >> 20 & 1) && (!(h[0] & 8) || (t >> 6 & 3) == 3);
}
static uint8_t tv_inv;                      /* the TR list's current run: tv_fades, no depth write */
static __attribute__((noinline)) void tv_aside(uint32_t s, uint32_t e) {   /* TR entries [s, e): one strip */
    const float x = TV_ASIDE;
    for (; s < e; s++) memcpy(&ta_entry(TA_TR, s)[1], &x, 4);
    DC_STAT(tv_strips++);
}
/* A complete TR run: h its header, aor the OR of its vertex colours, q / nv its first vertices and their number, z0 its depth
 * when dz is 0. */
static void tv_run(uint32_t *h, uint32_t aor, const float *q, uint32_t nv, int32_t z0, int32_t dz) {
    static const uint32_t full[4] = { 0, 0, 19, 14 };
    if (!nv) return;
    const uint32_t t = h[2], s = t >> 29, d = t >> 26 & 7, *c = (h[0] >> 16 & 3) == 2 ? tv.clip : full;
    const int none = (s == 0 && d == 1) || (!(aor >> 24) && tv_fades(h));
    const int zw = !(h[1] >> 26 & 1), f = (int)(h[1] >> 29);
    if (none && !zw) { tv_never(h); return; }
    if (f == PVR_DEPTHCMP_NEVER) return;
    const int wait = none && tv.n < TV_MAX;
    if (wait) { tv.p[tv.n++] = h; DC_STAT(tv_wait++); }
    if (f == PVR_DEPTHCMP_ALWAYS) {         /* does not depend on the depth below; what it leaves there: */
        if (zw && !dz && nv == 4 && tv_rect(q, c)) { tv.cov = 1; tv.cz = z0; memcpy(tv.cclip, c, sizeof tv.cclip); }
        else if (zw && (dz || z0 < tv.cz)) tv.cz = dz ? 0 : z0;
        return;
    }
    if (wait || !tv.n) return;
    if (tv.cov && !dz && z0 < tv.cz - TV_NEAR && (f == PVR_DEPTHCMP_GEQUAL || f == PVR_DEPTHCMP_GREATER) &&
        c[0] >= tv.cclip[0] && c[1] >= tv.cclip[1] && c[2] <= tv.cclip[2] && c[3] <= tv.cclip[3]) { tv_never(h); return; }
    tv.n = 0;                               /* a drawn run depends on the depth below: the runs waiting stay */
}
static inline void tz_run(uint32_t *h, int q, uint32_t ties) {   /* end of a run: h its header (NULL: sent before), q qualifies */
    if (h && q > 0) h[1] |= 7u << 29;
#ifndef DC_NOSTATS
    if (q > 0) tz_fix++; else tz_left += ties;
#else
    (void)ties;
#endif
}
/* ---------------- depth kept over a mid-frame flush ----------------
 * A scene that ends early goes on in a new one that starts from a copy of its colour; the PVR cannot load a depth buffer.
 * What the GS picture then misses first is the depth 2D code writes without colour: a full-screen quad of alpha 0, ZTST
 * ALWAYS, at the nearest Z (it hides every depth-tested draw behind it that follows), the alpha 0 window mask of the
 * Werehog radar. Those strips of the TR list - Z write, and either nothing visible (untextured, vertex alpha 0) or test
 * ALWAYS (they set the depth, visible or not) - are copied here as the list is sent, as alpha 0 strips; the next scene of
 * the same target starts its TR list with them (gs_pvr.c seg_ensure) and they are recorded again when that one is sent.
 * Belongs to one capture (zk_key), empty again when another scene is drawn into it and at the end of the
 * frame. Full: the rest is not kept (zk_over). A copy has the test of the entry as recorded, before the edits of this pass
 * (NEVER for a mask nothing later in THIS scene depends on: the next one's draws may). */
#define ZK_MAX 96u
static uint32_t zk_e[ZK_MAX][8], zk_n;
static pvr_ptr_t zk_cur, zk_key;            /* the open scene's capture; the capture the entries belong to */
static uint32_t zk_h[8], zk_c[8];           /* the run's header (as an invisible, untextured one); the last user clip */
static uint8_t zk_on, zk_hd, zk_new = 1;        /* run: 1 its alpha 0 strips, 2 every strip; header stored; scene stored none yet */
#ifndef DC_NOSTATS
static uint32_t zk_over;
#endif
static void zk_header(const uint32_t *p, uint32_t f, int w) {
    const uint32_t b = p[2] >> 26;          /* blend: source << 3 | destination */
    zk_hd = 0;
    zk_on = !w ? 0 : f == PVR_DEPTHCMP_ALWAYS || b == (PVR_BLEND_ZERO << 3 | PVR_BLEND_ONE) ? 2
          : !(p[0] & 8) && (b == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) || b == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_ONE)) ? 1 : 0;
    if (!zk_on) return;
    memcpy(zk_h, p, 32);
    zk_h[0] &= ~(8u | 4u | 1u);             /* no texture, no offset colour */
    zk_h[2] = (p[2] & 0x03FFFFFFu) | (uint32_t)(PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) << 26;
    zk_h[1] &= ~(1u << 25);                 /* (KOS's texture bit) */
    zk_h[3] = 0;
}
static __attribute__((noinline)) void zk_strip(uint32_t s, uint32_t e) {   /* TR entries [s, e): one strip */
    if (zk_new) { zk_new = 0; zk_n = 0; zk_key = zk_cur; }
    const uint32_t c = (zk_h[0] >> 16 & 3) != 0;
    if (zk_n + (zk_hd ? 0 : 1 + c) + (e - s) > ZK_MAX) {
#ifndef DC_NOSTATS
        if (!zk_over++) printf("PVR-NOTE: more than %u depth-only entries in a scene: not all kept over a flush\n", (unsigned)ZK_MAX);
#endif
        return;
    }
    if (!zk_hd) { if (c) memcpy(zk_e[zk_n++], zk_c, 32); memcpy(zk_e[zk_n++], zk_h, 32); zk_hd = 1; }
    for (; s < e; s++) { memcpy(zk_e[zk_n], ta_entry(TA_TR, s), 32); zk_e[zk_n][6] = 0; zk_e[zk_n++][7] = 0; }
}
static inline void zk_open(pvr_ptr_t rtt) {  /* a scene into rtt was accepted: what the kept entries hid there is drawn anew */
    zk_cur = rtt;
    if (rtt && rtt == zk_key) zk_n = 0;     /* (its masks are in this scene's TR list, or gone: a clear) */
}
void ta_zdrop(pvr_ptr_t capture) { if (capture && capture == zk_key) zk_n = 0; }   /* a scene that will be rendered into it exists */
uint32_t ta_zkeep(pvr_ptr_t capture, const uint32_t **e) { *e = zk_e[0]; return zk_key == capture ? zk_n : 0; }
static void tz_pass(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    const int track = l == TA_PT || (tz_done & ((1u << l) - 1)) != (1u << l) - 1;   /* depth only, no change */
    if (l != TA_TR && !tz_hold) {
        uint32_t n = 0;
        for (int i = 0; i < nseg; i++) if (seg[i].e[l] > seg[i].s[l]) n += seg[i].e[l] - seg[i].s[l];
        if (n > TZ_SMALL) tz_max = INT32_MAX;       /* unknown for the rest of the scene */
    }
    if (tz_max == INT32_MAX && l != TA_TR) { if (!keep_open) tz_done |= 1u << l; return; }
    uint32_t *h = NULL, ties = 0;
    int q = 0, first = 1;                   /* q: 1 the run qualifies so far, 0 no; first: next vertex starts a strip */
    uint32_t *th = NULL, aor = 0, nv = 0; float xy[8]; int32_t rz = 0, rd = 0;   /* the TR run for tv_run */
    if (l == TA_TR) tv.n = tv.cov = 0;      /* (a rectangle of a part sent before stays) */
    int32_t gt = 0, w = l == TA_PT || tz_w[l], z0 = 0, zm = 0, dz = 0, max = tz_max;
    uint32_t col = 0, st = 0;               /* the strip: OR of its colours, first entry */
    const uint16_t (*const f0)[2] = ta_farr[l], (*const fe)[2] = f0 + ta_farn[l], (*fr)[2] = f0;   /* far entries: ascending ranges */
    const int32_t fz = ta_farz[l] - TZ_ULP, fm = fz > 0x3F800000 ? fz : 0x3F800000;   /* fm: what a range may have written */
    uint32_t at = 0;
#define TZ_FAR (l != TA_TR || (zk_on != 2 && (!tv.n || (rd && nv >= 4))))
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        if (s < at) fr = f0;
        at = s;
        while (s < e) {
            uint32_t lim = e, in = 0;
            while (fr < fe && (*fr)[1] <= s) fr++;
            if (l != TA_TR && fr < fe && (*fr)[0] == s + 1 && first && max >= fm && ta_entry(l, s)[0] >> 29 == 4) {   /* header, far strips, header ..: nothing to learn from them */
                tz_run(h, q, ties); h = NULL; q = 0; ties = 0;
                do {
                    const uint32_t t = (*fr)[1];
                    if (t >= e || ta_entry(l, t)[0] >> 29 != 4) break;   /* (the last header and its range go the long way: more may follow them) */
                    DC_STAT((tz_far_chk(l, s + 1, t), tz_sk += t - s - 1));
                    s = t; fr++;
                } while (fr < fe && (*fr)[0] == s + 1);
            }
            if (l == TA_TR && fr < fe && (*fr)[0] == s + 1 && first) {   /* the same in the TR list */
                const uint32_t *p = ta_entry(l, s);
                if (p[0] >> 29 == 4) {
                    tz_run(h, q, ties); h = NULL; q = 0; ties = 0;           /* (as the header would do) */
                    if (th) { tv_run(th, aor, xy, nv, rz, rd); th = NULL; }
                    if (!tv.n) do {
                        const uint32_t t = (*fr)[1], nw = p[1] >> 26 & 1;
                        if (p[2] >> 26 == (PVR_BLEND_ZERO << 3 | PVR_BLEND_ONE) || (!nw && p[1] >> 29 == PVR_DEPTHCMP_ALWAYS) || t >= e) break;
                        const uint32_t *const u = ta_entry(l, t);
                        if (u[0] >> 29 != 4) break;
                        DC_STAT((tz_far_chk(l, s + 1, t), tz_sk += t - s - 1));
                        if (!nw && max < fm) max = fm;
                        s = t; p = u; fr++;
                    } while (fr < fe && (*fr)[0] == s + 1);
                }
            }
            if (fr < fe) {
                in = (*fr)[0] <= s;
                if ((*fr)[in] < lim) lim = (*fr)[in];
                if (in && first && TZ_FAR && (ta_entry(l, lim - 1)[0] >> 28 & 1)) {   /* (a range holds vertices only; its last strip may have been left open) */
                    DC_STAT((tz_far_chk(l, s, lim), tz_sk += lim - s));
                    q = 0; s = lim; aor |= 1u << 24; nv |= 4;
                    if (w && max < fm) max = fm;
                    continue;
                }
            }
            uint32_t *p = ta_entry(l, s), n = TA_CHUNK - (s & (TA_CHUNK - 1));
            if (n > lim - s) n = lim - s;
            s += n; DC_STAT(tz_rd += n);
            for (; n; n--, p += 8) {
                uint32_t c = p[0];
                if (c >> 29 == 7) {
                    /* the strip, or its part in this chunk, in one go */
                    if (first) { z0 = zm = (int32_t)p[3]; dz = 0; first = 0; col = 0; st = s - n; }
                    const uint32_t *const v0 = p, *v = p, *const pe = p + 8 * n;
                    __builtin_prefetch(p + 8);
                    for (;;) {
                        const int32_t z = (int32_t)p[3];
                        const uint32_t o = p[6];
                        __builtin_prefetch(p + 16);
                        dz |= z ^ z0; col |= o;
                        if (z > zm) zm = z;
                        if (c >> 28 & 1 || p + 8 == pe) break;
                        p += 8; c = p[0];
                    }
                    n = (uint32_t)(pe - p) / 8;
                    if (th) {
                        if (!nv) rz = (int32_t)v[3];
                        for (uint32_t k = nv; k < 4 && v <= p; k++, v += 8) memcpy(&xy[2 * k], &v[1], 8);
                        nv += (uint32_t)(p - v0) / 8 + 1;
                        rd |= dz | (z0 ^ rz); aor |= col;
                    }
                    if (c & (1u << 28)) {   /* end of strip */
                        if (q && (dz || z0 < max || (gt && z0 - TZ_ULP <= max))) q = 0;
                        if (h && !dz && z0 == max) ties++;
                        if (dz) zm -= TZ_ULP;
                        else if (w && h && l == TA_TR) tz_hold = TZ_HOLD;
                        if (w && zm > max) max = zm;
                        if (l == TA_TR && zk_on && (zk_on == 2 || !(col >> 24))) zk_strip(st, s - n + 1);
                        if (l == TA_TR && tv_inv && !(col >> 24)) tv_aside(st, s - n + 1);
                        first = 1;
                        if (in && n > 1 && TZ_FAR) { s -= n - 1; DC_STAT(tz_rd -= n - 1); break; }
                    }
                } else if (c >> 29 == 4) {
                    if (l != TA_TR) while (n > 1 && p[8] >> 29 == 4) { p += 8; n--; }   /* (the last of several counts: ta_pack's copies) */
                    tz_run(h, q, ties);
                    if (l == TA_TR) { if (th) tv_run(th, aor, xy, nv, rz, rd); th = p; aor = nv = 0; rd = 0; }
                    const uint32_t f = p[1] >> 29;
                    h = !track && (f == PVR_DEPTHCMP_GEQUAL || f == PVR_DEPTHCMP_GREATER) ? p : NULL;
                    q = h != NULL; gt = f == PVR_DEPTHCMP_GREATER; ties = 0;
                    w = l == TA_PT || !((p[1] >> 26) & 1);
                    if (l == TA_TR) { zk_header(p, f, w); tv_inv = !w && f != PVR_DEPTHCMP_NEVER && tv_fades(p); }
                } else if (c >> 29 == 1 && l == TA_TR) {   /* user clip of the headers from here on: ends the run */
                    if (th) { tz_run(h, q, ties); h = NULL; ties = 0; tv_run(th, aor, xy, nv, rz, rd); th = NULL; }
                    memcpy(tv.clip, &p[4], sizeof tv.clip); memcpy(zk_c, p, 32);
                }
            }
        }
    }
    tz_run(h, keep_open ? 0 : q, ties);     /* (the last run of a streamed part may go on in the next part) */
    if (th && !keep_open) { tv_run(th, aor, xy, nv, rz, rd); for (int i = 0; i < tv.n && !ta_keepz; i++) tv_never(tv.p[i]); }   /* (ta_keepz: the next pass may depend on their depth) */
#undef TZ_FAR
    if (!first && w && zm > max) max = zm;
    tz_max = max; tz_w[l] = (uint8_t)w;
    if (!keep_open) tz_done |= 1u << l;
}
/* ---------------- opaque layers at the head of the translucent list ----------------
 * 2D code blends every layer (SRCALPHA, INVSRCALPHA), also pictures without alpha drawn at full vertex alpha: a title or menu background
 * of several full-screen layers is shaded layer by layer (title: 7 layers, 32 ms, estimate). Runs that copy their pixels - ONE,ZERO, or that
 * blend with every vertex alpha 255 and no texture alpha - with test ALWAYS and no depth write, before anything else in the TR list,
 * give the same picture at the end of the opaque list, where only the top one of a pixel is shaded. Only without punch-through
 * entries (drawn between the two lists) and with whole lists at hand (ta_scene). The headers are changed here. All of it is in segment
 * si: entries [s, s + n), sent between two invisible strips where the clip may change (ta_send_list); end: clip state of its last strip;
 * clip: the user clip the rest of the TR list goes on with.
 * flat (the title, ta_scene): the opaque list has been through tz_pass and wrote no depth, so GEQUAL passes everywhere as ALWAYS does (tz_run
 * makes it that, but only when the TR list is sent: until 2026-12-28 no layer of the title was moved, all came with GEQUAL); a vertex alpha of
 * 254 (the GS's 0x7F) counts as 255: at most one step of 255 in a colour. */
static struct { uint32_t s, n, end, clip[8]; int si, clipped; } tl;
static inline __attribute__((always_inline)) int tz_copies(const uint32_t *h, const int flat) {   /* 2: this header's strips copy their pixels or draw nothing, 1: if all vertex alphas are 255, 0: neither */
    const uint32_t t = h[2], b = t >> 26, f = h[1] >> 29;
    if (f == PVR_DEPTHCMP_NEVER) return 2;
    if ((f != PVR_DEPTHCMP_ALWAYS && !(flat && f == PVR_DEPTHCMP_GEQUAL)) || !(h[1] >> 26 & 1)) return 0;
    if (b == (PVR_BLEND_ONE << 3 | PVR_BLEND_ZERO)) return 2;
    if (b != (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA)) return 0;
    return !(h[0] & 8) || ((t >> 19 & 1) && (t >> 6 & 1));     /* textured: MODULATE or MODULATEALPHA, texture alpha off */
}
static inline __attribute__((always_inline)) uint32_t tz_lead(const ta_seg_t *seg, int nseg, const int flat) {
    int k = -1;
    tl.n = tl.end = 0; tl.clipped = 0;
    for (int i = 0; i < nseg; i++) {
        if (seg[i].e[TA_PT] > seg[i].s[TA_PT]) return 0;
        if (k < 0 && seg[i].e[TA_TR] > seg[i].s[TA_TR]) k = i;
    }
    if (k < 0) return 0;
    tl.si = k; tl.s = seg[k].s[TA_TR];
    const uint32_t e = seg[k].e[TA_TR];
    for (uint32_t s = tl.s; s < e;) {       /* a run: its clip rectangle, if it changes, and header, then vertices */
        const uint32_t *const u = ta_entry(TA_TR, s); const uint32_t c = u[0] >> 29 == 1, i0 = s + c;
        uint32_t *const h = ta_entry(TA_TR, i0 < e ? i0 : s), i = i0 + 1, a = ~0u;
        const int how = h[0] >> 29 == 4 ? tz_copies(h, flat) : 0;
        if (!how) break;
        for (; i < e; i++) { const uint32_t *const p = ta_entry(TA_TR, i); if (p[0] >> 29 != 7) break; a &= p[6]; }
        if (how == 1 && (h[2] >> 20 & 1) && a >> 24 < (flat ? 254u : 255u)) break;
        const int in = (h[0] >> 16 & 3) != 0;
        if (in && !c && !tl.clipped) break; /* (no rectangle yet: clip_to always sends one first) */
        if (c) { memcpy(tl.clip, u, 32); tl.clipped = 1; }
        tl.end = in ? 1u << 31 | tl.clip[4] << 15 | tl.clip[5] << 10 | tl.clip[6] << 5 | tl.clip[7] : 0;
        h[0] &= ~(7u << 24);
        if (h[1] >> 29 == PVR_DEPTHCMP_GEQUAL) h[1] |= 7u << 29;
        h[2] = (h[2] & 0x03EFFFFFu) | (uint32_t)(PVR_BLEND_ONE << 3 | PVR_BLEND_ZERO) << 26;
        s = i; tl.n = s - tl.s;
    }
    return tl.n;
}
/* The opaque list has gone: the TR list starts behind the lead, with its clip rectangle. */
static void tz_rest(ta_seg_t *seg) {
    uint32_t s = tl.s + tl.n;
    if (tl.clipped) memcpy(ta_entry(TA_TR, --s), tl.clip, 32);
    seg[tl.si].s[TA_TR] = s;
    tl.n = 0;
}
static void tz_pass_end(void) { tz_done = 0; memset(tz_w, 0, sizeof tz_w); }   /* new lists in the same scene: tz_max goes on, the depth buffer is kept */
static void tz_scene_end(void) {
    if (tz_hold) tz_hold--;
    tz_max = 0; tz_done = 0; memset(tz_w, 0, sizeof tz_w);
    zk_new = 1; zk_on = 0; zk_hd = 0;
#ifndef DC_NOSTATS
    if (!(++tz_scn & 1023)) { printf("PVR-NOTE: depth ties: %lu runs sent with ALWAYS, %lu strips left to the PVR; invisible layers: %lu runs dropped, "
                                      "%lu wrote depth, %lu strips of alpha 0; %lu entries read, %lu far (1024 scenes)\n", (unsigned long)tz_fix, (unsigned long)tz_left, (unsigned long)tv_drop, (unsigned long)tv_wait, (unsigned long)tv_strips, (unsigned long)tz_rd, (unsigned long)tz_sk); tz_rd = tz_sk = tz_fix = tz_left = tv_drop = tv_wait = tv_strips = 0; }
#endif
}

