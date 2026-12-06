/* On-device asset pipeline check (not game code): reads a stage container from the
 * converted ONEPS2.AFS through the ADXF replacement (DCZ1 inflate), uploads its .DT
 * textures to PVR VRAM, draws them as pages, and streams ADX music via AICA. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "platform/cri_adxf_dc.h"
#include "platform/dc_tex.h"
#include "platform/dc_adx.h"
#include "platform/dc_platform.h"

#define MAXT 96
static dc_tex g_tex[MAXT];
static int g_nt, g_seen;

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static void walk(const uint8_t *b, uint32_t len) {
    uint32_t n, i;
    if (len < 8 || memcmp(b, "one.", 4)) return;
    n = rd32(b + 4);
    for (i = 0; i < n && 8 + i * 64 + 64 <= len; i++) {
        const uint8_t *e = b + 8 + i * 64;
        uint32_t off = rd32(e + 56), sz = rd32(e + 60);
        if (off + sz > len) continue;
        if (sz >= 8 && !memcmp(b + off, "one.", 4)) walk(b + off, sz);
        else if (dc_tex_is_dt(b + off, sz)) {
            g_seen++;
            if (g_nt < MAXT && dc_tex_upload(b + off, sz, &g_tex[g_nt]) == 0) g_nt++;
        }
    }
}

static void quad(const dc_tex *t, float x, float y, float s) {
    pvr_poly_hdr_t hdr; pvr_vertex_t v;
    dc_tex_poly_hdr(&hdr, t, PVR_LIST_TR_POLY, 1);
    pvr_prim(&hdr, sizeof hdr);
    v.flags = PVR_CMD_VERTEX; v.argb = 0xffffffff; v.oargb = 0; v.z = 1;
    v.x = x;     v.y = y + s; v.u = 0; v.v = 1; pvr_prim(&v, sizeof v);
    v.x = x;     v.y = y;     v.u = 0; v.v = 0; pvr_prim(&v, sizeof v);
    v.x = x + s; v.y = y + s; v.u = 1; v.v = 1; pvr_prim(&v, sizeof v);
    v.flags = PVR_CMD_VERTEX_EOL; v.x = x + s; v.y = y; v.u = 1; v.v = 0; pvr_prim(&v, sizeof v);
}

int showcase_run(int afs_id, const char *music, int frames) {
    ADXF f = ADXF_OpenAfs(0, afs_id);
    int nsct, r, frame;
    uint8_t *buf;
    uint64_t t0 = timer_ms_gettime64();
    if (!f) { printf("UNLEASHED-DC: showcase open %d FAIL\n", afs_id); return -1; }
    nsct = ADXF_GetFsizeSct(f);
    buf = (uint8_t *)memalign(32, (size_t)nsct * 2048);
    r = buf ? ADXF_ReadNw(f, nsct, buf) : -1;
    printf("UNLEASHED-DC: afs %d bytes %d read %d (%llu ms) magic %.4s\n", afs_id, (int)ADXF_GetFsizeByte(f), r,
           (unsigned long long)(timer_ms_gettime64() - t0), buf ? (char *)buf : "-");
    if (r != nsct) return -1;
    walk(buf, (uint32_t)ADXF_GetFsizeByte(f));
    ADXF_Close(f); free(buf);
    printf("UNLEASHED-DC: textures found %d uploaded %d, VRAM free %lu\n", g_seen, g_nt, (unsigned long)pvr_mem_available());
    printf("UNLEASHED-DC: music %s %s\n", music, dc_adx_play(music) == 0 ? "playing" : "FAIL");
    for (frame = 0; frame < frames; frame++) {
        int page = (frame / 120) % ((g_nt + 11) / 12 ? (g_nt + 11) / 12 : 1), i;
        dc_adx_poll();
        pvr_wait_ready(); pvr_scene_begin();
        pvr_list_begin(PVR_LIST_TR_POLY);
        for (i = 0; i < 12 && page * 12 + i < g_nt; i++) quad(&g_tex[page * 12 + i], 16 + (i % 4) * 156, 16 + (i / 4) * 152, 144);
        pvr_list_finish(); pvr_scene_finish();
        if (frame == 299) printf("UNLEASHED-DC: audio samples played %lu\n", (unsigned long)dc_adx_position());
    }
    dc_adx_stop();
    return 0;
}
