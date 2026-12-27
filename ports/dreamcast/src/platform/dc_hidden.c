/* Hidden lists: for boxes of 20 units along the course, cut into 64 cells of 5, the course meshes that are behind other course from every
 * place in those cells, whatever the direction.  The build works them out (assets/tools/sno/hidden.py) and puts them behind the stage's own
 * clip boxes, in the file clip_cube.wcb, so the game loads and frees them with the stage.  Here: find the camera's cell, one bit a mesh.
 *
 * A list holds only while every part it counts on as a hider is switched on: the game's clip boxes, a script or the pager's stage parts can
 * take one away.  Not all on, no record for the cell, no table, another view (the place comes from the view matrix of the draw): nothing is
 * hidden.  Parts that are animated, on a path or numbered as sky are neither hiders nor hidden.
 *
 * Table, little endian, 4-byte aligned, at the end of the clip boxes (file + 0x20 + 0xA0 x their number):
 *   u32 "HID1", u32 check (another table: another word), u16 models, u16 records, u32 size | stage << 20
 *   models:  u16 code (letter << 10 | type << 7 | number), u16 vertex lists                          (4 bytes)
 *   records: u32 key (box x, y, z + 512, 10 bits each, x on top), u64 cells (x + 4 y + 16 z), u16 hidden, u16 hiders   (16; sorted by key)
 *   lists, addressed in bytes from the start of the lists: hidden: n, then n x (model, k, k bytes of bits; k = 255: the whole model);
 *     hiders: n, then n models
 * Host test: tests/asm_c/test_hidden.sh. */
#include <string.h>
#include "dc_hidden.h"

#define W(a)  (*(volatile uint32_t *)(uintptr_t)(a))
#define B(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define FL(a) (*(volatile float *)(uintptr_t)(a))
#define HD_VIEW  0x0087C1E0u
#define HD_OWNER 0x00872CE8u   /* the stage's display manager; + 0x5B0: its clip box file */
#define HD_VTCHIP 0x0084B070u
#define HD_MODELS 160u
#define HD_CUB   0x2E425543u
#define HD_MAGIC 0x31444948u

typedef struct { uint32_t key, cell[2]; uint16_t hid, on; } hd_rec_t;
uint32_t dc_hid_cur[2];
extern uint32_t dc_nncull_pic;   /* counts pictures */
static struct {
    uint32_t file, check, nmod, nrec, size, name[2];   /* name: the models' "stg161_" as two words */
    const uint16_t *mod; const hd_rec_t *rec; const uint8_t *lst;
    uint32_t pic, eye[3];        /* of the last look-up: the picture, the words of the camera's place */
    uint32_t cx, cy, cz;         /* the cell the lists below are for */
    const hd_rec_t *now;         /* its record */
    uint32_t live;               /* its hiders are all on in this picture */
} hd;
static uint32_t hd_chip[HD_MODELS];      /* the part last drawn as this model */
static uint32_t hd_bits[HD_MODELS][2];
static uint8_t hd_all[HD_MODELS];
#ifndef DC_NOSTATS
static struct { uint32_t pics, live, parts, some; } hd_st;
#define HD_STAT(x) (x)
#else
#define HD_STAT(x) ((void)0)
#endif

static int hd_ram(uint32_t a) { return a - 0x00100000u < 0x01F00000u && !(a & 3u); }
static uint32_t hd_code(uint32_t c) { return W(c + 0x4C) << 10 | W(c + 0x50) << 7 | W(c + 0x3C); }
static int hd_still(uint32_t c) {        /* an ordinary part that stands where the build saw it */
    return W(c + 0x4C) < 8u && W(c + 0x50) - 1u < 2u && W(c + 0x3C) < 128u && !(W(c + 0x24) & 3u) && (int32_t)W(c + 0x40) < 0 && !B(c + 0x2A)
        && W(c + 0x170) == hd.name[0] && (W(c + 0x174) & 0xFFFFFFu) == hd.name[1];     /* "stg161_o_A12": of the table's stage; a boss uses the same letters and numbers again */
}

/* the loaded stage's table: 0 none */
static int hd_table(void) {
    const uint32_t own = W(HD_OWNER), f = hd_ram(own) ? W(own + 0x5B0) : 0;
    if (!hd_ram(f) || W(f) != HD_CUB || W(f + 8) - 1u >= 256u) { hd.file = 0; return 0; }
    const uint32_t t = f + 0x20 + W(f + 8) * 0xA0u;
    if (W(t) != HD_MAGIC) { hd.file = 0; return 0; }
    if (f == hd.file && W(t + 4) == hd.check) return 1;
    hd.file = 0;
    const uint32_t nmod = W(t + 8) & 0xFFFFu, nrec = W(t + 8) >> 16, size = W(t + 12) & 0xFFFFFu, stage = W(t + 12) >> 20;
    if (nmod > HD_MODELS || size > 0x20000u || 16u + nmod * 4u + nrec * 16u > size) return 0;
    hd.check = W(t + 4); hd.nmod = nmod; hd.nrec = nrec; hd.size = size;
    hd.mod = (const uint16_t *)(uintptr_t)(t + 16); hd.rec = (const hd_rec_t *)(uintptr_t)(t + 16 + nmod * 4u); hd.lst = (const uint8_t *)(hd.rec + nrec);
    hd.name[0] = 0x00677473u | ('0' + stage / 100u % 10u) << 24; hd.name[1] = ('0' + stage / 10u % 10u) | ('0' + stage % 10u) << 8 | '_' << 16;
    hd.now = 0; hd.cx = ~0u; hd.pic = ~dc_nncull_pic;
    memset(hd_chip, 0, sizeof hd_chip);
    hd.file = f;
    return 1;
}
static uint32_t hd_model(uint32_t c) {   /* the table's number of this part's model, or HD_MODELS; the codes are in order */
    const uint32_t code = hd_code(c);
    uint32_t a = 0, b = hd.nmod;
    while (a < b) { const uint32_t m = (a + b) >> 1, v = hd.mod[2 * m]; if (v == code) return m; if (v < code) a = m + 1; else b = m; }
    return HD_MODELS;
}
static void hd_find(uint32_t cx, uint32_t cy, uint32_t cz) {   /* the record of a cell; its list as bits a model */
    hd.cx = cx; hd.cy = cy; hd.cz = cz; hd.now = 0;
    const uint32_t x = (uint32_t)((int32_t)cx >> 2) + 512u, y = (uint32_t)((int32_t)cy >> 2) + 512u, z = (uint32_t)((int32_t)cz >> 2) + 512u;
    if (x >= 1024u || y >= 1024u || z >= 1024u) return;
    const uint32_t key = x << 20 | y << 10 | z, i = (cx & 3u) + 4u * (cy & 3u) + 16u * (cz & 3u);
    uint32_t a = 0, b = hd.nrec;
    while (a < b) { const uint32_t m = (a + b) >> 1; if (hd.rec[m].key < key) a = m + 1; else b = m; }
    for (; a < hd.nrec && hd.rec[a].key == key; a++) if (hd.rec[a].cell[i >> 5] >> (i & 31u) & 1u) {
        memset(hd_bits, 0, sizeof hd_bits); memset(hd_all, 0, sizeof hd_all);
        const uint8_t *p = hd.lst + hd.rec[a].hid;
        for (uint32_t n = *p++; n; n--) {
            const uint32_t m = p[0], k = p[1];
            p += 2;
            if (m >= HD_MODELS || (k > 8u && k != 255u)) return;
            if (k == 255u) { hd_all[m] = 1; continue; }
            for (uint32_t j = 0; j < k; j++) hd_bits[m][j >> 2] |= (uint32_t)*p++ << (8u * (j & 3u));
        }
        hd.now = &hd.rec[a];
        return;
    }
}
static uint32_t hd_live(void) {          /* every part the list counts on is there and on */
    const uint8_t *p = hd.lst + hd.now->on;
    for (uint32_t n = *p++; n; n--) {
        const uint32_t m = *p++, c = m < hd.nmod ? hd_chip[m] : 0;
        if (!c || W(c + 0x1C) != HD_VTCHIP || !W(c + 0x194) || !B(c + 0x28) || !hd_still(c) || hd_code(c) != hd.mod[2 * m]) return 0;
    }
    return 1;
}
static uint32_t hd_floor(float v) { const int32_t i = (int32_t)v; return (uint32_t)(i - ((float)i > v)); }

int dc_hid_part(uint32_t c) {
    dc_hid_end();
    if (hd.pic != dc_nncull_pic || !hd.file) {
        hd.live = 0;
        if (!hd_table()) { hd.pic = dc_nncull_pic; return 0; }
    }
    if (!hd_still(c)) return 0;
    const uint32_t m = hd_model(c);
    if (m == HD_MODELS) return 0;
    hd_chip[m] = c;
    float e[3];
    for (uint32_t j = 0; j < 3; j++)
        e[j] = -(FL(HD_VIEW + 48) * FL(HD_VIEW + 16 * j) + FL(HD_VIEW + 52) * FL(HD_VIEW + 16 * j + 4) + FL(HD_VIEW + 56) * FL(HD_VIEW + 16 * j + 8));
    uint32_t w[3];
    memcpy(w, e, 12);
    if (hd.pic != dc_nncull_pic || w[0] != hd.eye[0] || w[1] != hd.eye[1] || w[2] != hd.eye[2]) {
        hd.pic = dc_nncull_pic; memcpy(hd.eye, w, 12); hd.live = 0;
        HD_STAT(hd_st.pics++);
        if (!(e[0] > -10000.0f && e[0] < 10000.0f && e[1] > -10000.0f && e[1] < 10000.0f && e[2] > -10000.0f && e[2] < 10000.0f)) return 0;
        const uint32_t x = hd_floor(e[0] * 0.2f), y = hd_floor(e[1] * 0.2f), z = hd_floor(e[2] * 0.2f);
        if (x != hd.cx || y != hd.cy || z != hd.cz) hd_find(x, y, z);
        hd.live = hd.now && hd_live();
        HD_STAT(hd_st.live += hd.live);
    }
    if (!hd.live) return 0;
    if (hd_all[m]) { HD_STAT(hd_st.parts++); return 1; }
    dc_hid_cur[0] = hd_bits[m][0]; dc_hid_cur[1] = hd_bits[m][1];
    HD_STAT(hd_st.some += (dc_hid_cur[0] | dc_hid_cur[1]) != 0);
    return 0;
}

#ifndef DC_NOSTATS
#include <stdio.h>
void dc_hid_report(void) {
    printf("GFX: hidden lists: table %lu bytes, %lu records; views %lu, with a list %lu; parts left out %lu, partly %lu\n", (unsigned long)(hd.file ? hd.size : 0),
           (unsigned long)(hd.file ? hd.nrec : 0), (unsigned long)hd_st.pics, (unsigned long)hd_st.live, (unsigned long)hd_st.parts, (unsigned long)hd_st.some);
    memset(&hd_st, 0, sizeof hd_st);
}
#else
void dc_hid_report(void) {}
#endif
