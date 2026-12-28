/* Did all of a scene arrive at the TA? (stats and bench builds; part of pvr_ta.c) KOS notes where the TA's parameter position stands when a
 * scene's last list has ended (pvr_state.vtx_buf_used: TA_ITP_CURRENT - the set's start). The entries sent say how much it stores
 * at least: per object (<= the header's strip length in triangles) 12 bytes and its vertices, two of them repeated after the first
 * object of a strip. Only objects count of which a triangle with an area reaches the target and the user clip (its box alone may, past
 * a corner: a real picture has such objects, and one the TA drops made the scene look short); the others' bytes are `maybe`.
 * Less stored than that: data was lost on its way, or the vertex memory was full (perf line, X letter j).
 * Reads every entry of the scene (about 5 ms on a console, estimate): one large scene (buffer set 0) in ITP_EVERY, its time left out of the
 * update's (dc_perf_clock). Flycast's position never
 * moves: no reading there, nothing is counted. */
#if defined(DC_BENCH) || !defined(DC_NOSTATS)
#ifdef DC_NOSTATS
#define ITP_EVERY 61u
#else
#define ITP_EVERY 31u
#endif
static struct {
    int on, nv, tri, max, vis, clip, vsize;
    float px[2], py[2], w, h, x0, y0, x1, y1;       /* the strip's last two vertices; the target; the clip rectangle */
    uint32_t min, maybe;                            /* bytes of this scene */
    uint32_t seen, scenes, noread, bad, bad_by;     /* scenes: large, compared, without a reading, short; bytes missing in the last */
    uint32_t max_maybe;
} ip;
static void itp_unit(void) {
    const uint32_t b = 12u + (uint32_t)((ip.tri + 2) * ip.vsize);
    if (ip.tri > 0) { if (ip.vis) ip.min += b; else ip.maybe += b; }
    ip.tri = 0; ip.vis = 0;
}
/* the triangle (px, py, x, y) has an area, and no edge of it has the whole rectangle r on its outer side */
static int itp_reach(float x, float y, const float *r) {
    const float vx[3] = { ip.px[0], ip.px[1], x }, vy[3] = { ip.py[0], ip.py[1], y };
    const float a = (vx[1] - vx[0]) * (vy[2] - vy[0]) - (vx[2] - vx[0]) * (vy[1] - vy[0]);
    if (!(a > 0.01f || a < -0.01f)) return 0;
    for (int i = 0; i < 3; i++) {
        const int j = i == 2 ? 0 : i + 1;
        float ex = vx[j] - vx[i], ey = vy[j] - vy[i];
        if (a < 0) { ex = -ex; ey = -ey; }
        /* the rectangle's corner farthest to the inner side */
        if (ex * ((ex > 0 ? r[3] : r[1]) - vy[i]) - ey * ((ey > 0 ? r[0] : r[2]) - vx[i]) <= 0) return 0;
    }
    return 1;
}
static void itp_entries(const uint32_t *e, uint32_t n) {
    for (; n; n--, e += 8) {
        const uint32_t w = e[0], type = w >> 29;
        if (type == 7) {
            float x, y;
            memcpy(&x, e + 1, 4); memcpy(&y, e + 2, 4);
            if (ip.nv >= 2) {
                if (ip.tri >= ip.max) itp_unit();
                ip.tri++;
                if (!ip.vis && ip.clip != 3) {
                    float ax = x, bx = x, ay = y, by = y;
                    for (int k = 0; k < 2; k++) {
                        if (ip.px[k] < ax) ax = ip.px[k];
                        if (ip.px[k] > bx) bx = ip.px[k];
                        if (ip.py[k] < ay) ay = ip.py[k];
                        if (ip.py[k] > by) by = ip.py[k];
                    }
                    const int c = ip.clip == 2;     /* a pixel inside: no argument about edges */
                    float r[4] = { 1.0f, 1.0f, ip.w - 1.0f, ip.h - 1.0f };
                    if (c) {
                        if (r[0] < ip.x0 + 1.0f) r[0] = ip.x0 + 1.0f;
                        if (r[1] < ip.y0 + 1.0f) r[1] = ip.y0 + 1.0f;
                        if (r[2] > ip.x1 - 1.0f) r[2] = ip.x1 - 1.0f;
                        if (r[3] > ip.y1 - 1.0f) r[3] = ip.y1 - 1.0f;
                    }
                    ip.vis = bx > r[0] && by > r[1] && ax < r[2] && ay < r[3] && itp_reach(x, y, r);
                }
            }
            ip.px[0] = ip.px[1]; ip.py[0] = ip.py[1]; ip.px[1] = x; ip.py[1] = y;
            ip.nv++;
            if (w & 1u << 28) { itp_unit(); ip.nv = 0; }
        } else if (type == 4) {
            static const uint8_t sl[4] = { 1, 2, 4, 6 };
            ip.max = sl[w >> 18 & 3]; ip.clip = (int)(w >> 16 & 3); ip.nv = 0; ip.tri = 0; ip.vis = 0;
            ip.vsize = 16 + (w & 8 ? (w & 1 ? 4 : 8) : 0) + (w & 4 ? 4 : 0);
        } else if (type == 1) {
            ip.x0 = 32.0f * (float)(e[4] & 63); ip.y0 = 32.0f * (float)(e[5] & 31);
            ip.x1 = 32.0f * (float)((e[6] & 63) + 1); ip.y1 = 32.0f * (float)((e[7] & 31) + 1);
        }
    }
}
static void itp_open(uint32_t w, uint32_t h, int large) {    /* the scene before has gone to the renderer: KOS has its position */
    if (ip.on) {
        const uint32_t used = (uint32_t)pvr_state.vtx_buf_used;
        ip.on = 0;
        if (!used || used > 0x400000u) ip.noread++;
        else {
            ip.scenes++;
            if (ip.maybe > ip.max_maybe) ip.max_maybe = ip.maybe;
            if (used < ip.min) { ip.bad++; ip.bad_by = ip.min - used; dc_perf_vf[DCV_TASHORT]++; }
        }
    }
    if (!large || ip.seen++ % ITP_EVERY) return;
    ip.on = 1; ip.nv = ip.tri = ip.vis = ip.clip = 0; ip.min = ip.maybe = 0;
    ip.w = w ? (float)w : 640.0f; ip.h = h ? (float)h : 480.0f;
    pvr_state.vtx_buf_used = 0;                             /* a scene whose lists did not end so leaves no reading */
}
#define ITP_ENTRIES(p, n) do { if (ip.on) { const uint64_t t_ = timer_us_gettime64(); itp_entries((const uint32_t *)(const void *)(p), (n)); dc_perf_chk_us += (uint32_t)(timer_us_gettime64() - t_); } } while (0)
#else
#define itp_open(w, h, s) ((void)0)
#define ITP_ENTRIES(p, n) ((void)0)
#endif
