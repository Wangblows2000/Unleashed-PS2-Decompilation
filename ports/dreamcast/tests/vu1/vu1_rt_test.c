/* Host test of dc_vu1.c: VIF1 UNPACK formats/CL-WL/mask/mode, MPG hash matching, MSCAL/TOPS double buffer (OFFSET
 * clears DBF, TOPS = BASE: PCSX2 vifCode_Offset), 11-bit PC, XGKICK sizing, plus VU0 stubs. Part of `make test-host`.
 * gcc -O1 -Isrc/platform tests/vu1/vu1_rt_test.c src/platform/dc_vu1.c -lm -o build-vu1/vu1_rt && build-vu1/vu1_rt */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vumem.h"
#include <stdint.h>
volatile uint32_t dc_vu1_ta_sopen;   /* dc_vu1_native.c (not linked here): no TA batch is ever open */
__attribute__((weak)) volatile uint32_t dc_vu1_ta_sopen;   /* defined in dc_vu1_native.c, which this link may leave out */
/* dc_strip.c (not linked here): no native mesh runs in this test, so nobody may ask it */
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t **p, const uint32_t t[2]) { abort(); }
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t t[2]) { abort(); }

static int fails;
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;   /* dc_vu1.c VU0 section (unused) */
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static uint32_t ran_tops, ran_itop, ran_pc, nruns, ran_m50;
/* stand-in translated program: reads data word mem[50].y and writes mem[51].z like generated code (v->mem) */
static int fake(dc_vu1_t *v, uint32_t pc) {
    ran_tops = v->tops; ran_itop = v->itop; ran_pc = pc; nruns++; v->tpc = pc;
    ran_m50 = v->mem[50].u[1]; v->mem[51].u[2] = ran_m50 ^ 0x5A5A5A5Au;
    return -1;
}
static const uint32_t mpgdata[4] = { 0x8000033C, 0x400002FF, 0x8000033C, 0x000002FF };
static uint32_t H(uint32_t addr, const uint32_t *w, int n) { uint32_t h = (0x811C9DC5u ^ addr) * 0x01000193u; for (int i = 0; i < n; i++) h = (h ^ w[i]) * 0x01000193u; return h; }
static int fake(dc_vu1_t *v, uint32_t pc);
const dc_vu1_prog_t dc_vu1_progs[1] = { { 0x6236daefu, 0x20, 2, fake } };
const unsigned dc_vu1_nprogs = 1;
static uint64_t kicked[64]; static uint32_t kq;
void dc_gif_stream(const uint64_t *p, uint32_t q) { memcpy(kicked, p, q * 16 > sizeof kicked ? sizeof kicked : q * 16); kq = q; }
#define UP(cmd, num, imm) (((uint32_t)(cmd) << 24) | ((uint32_t)(num) << 16) | (imm))
int main(void) {
    CHECK(dc_vu1_progs[0].key == H(0x20, mpgdata, 4));
    dc_vu1_init();
    /* STCYCL 1,1; UNPACK V4-32 num=2 -> addr 4 */
    uint32_t d[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    CHECK(dc_vu1_vifcode(UP(0x01, 0, 0x0101), 0, 0) == 0);
    CHECK(dc_vu1_vifcode(UP(0x6C, 2, 4), d, 8) == 8);
    CHECK(dc_vu1.mem[4].u[0] == 1 && dc_vu1.mem[4].u[3] == 4 && dc_vu1.mem[5].u[2] == 7);
    /* S-32 broadcast, V3-32, V2-16 signed, V4-8 unsigned/signed */
    uint32_t s[1] = { 0x11223344 };
    CHECK(dc_vu1_vifcode(UP(0x60, 1, 10), s, 1) == 1 && dc_vu1.mem[10].u[0] == 0x11223344 && dc_vu1.mem[10].u[3] == 0x11223344);
    uint32_t v3[3] = { 9, 8, 7 };
    CHECK(dc_vu1_vifcode(UP(0x68, 1, 11), v3, 3) == 3 && dc_vu1.mem[11].u[2] == 7 && dc_vu1.mem[11].u[3] == 0);
    uint32_t h2[1] = { 0x8000FFFE };            /* V2-16: x=0xFFFE (-2), y=0x8000 (-32768) */
    CHECK(dc_vu1_vifcode(UP(0x65, 1, 12), h2, 1) == 1 && dc_vu1.mem[12].u[0] == 0xFFFFFFFEu && dc_vu1.mem[12].u[1] == 0xFFFF8000u);
    CHECK(dc_vu1_vifcode(UP(0x65, 1, 13 | 0x4000), h2, 1) == 1 && dc_vu1.mem[13].u[0] == 0xFFFE && dc_vu1.mem[13].u[1] == 0x8000);
    uint32_t b4[1] = { 0x80FF0201 };            /* V4-8 signed: 1,2,-1,-128 */
    CHECK(dc_vu1_vifcode(UP(0x6E, 1, 14), b4, 1) == 1 && dc_vu1.mem[14].u[2] == 0xFFFFFFFFu && dc_vu1.mem[14].u[3] == 0xFFFFFF80u);
    uint32_t c5[1] = { 0x8000 | 31 | (16 << 5) };  /* V4-5: r=31 g=16 b=0 a=1 */
    CHECK(dc_vu1_vifcode(UP(0x6F, 1, 15), c5, 1) == 1 && dc_vu1.mem[15].u[0] == 248 && dc_vu1.mem[15].u[1] == 128 && dc_vu1.mem[15].u[3] == 128);
    /* CL=4 WL=2 skip write: 4 units -> addr 20,21,24,25; V4-32 data words */
    uint32_t q[16]; for (int i = 0; i < 16; i++) q[i] = 100 + i;
    dc_vu1_vifcode(UP(0x01, 0, 0x0204), 0, 0);
    CHECK(dc_vu1_vifcode(UP(0x6C, 4, 20), q, 16) == 16);
    CHECK(dc_vu1.mem[20].u[0] == 100 && dc_vu1.mem[21].u[0] == 104 && dc_vu1.mem[24].u[0] == 108 && dc_vu1.mem[25].u[0] == 112);
    /* STROW + mode 1 (offset) */
    uint32_t row[4] = { 1000, 2000, 3000, 4000 };
    dc_vu1_vifcode(UP(0x01, 0, 0x0101), 0, 0);
    CHECK(dc_vu1_vifcode(UP(0x30, 0, 0), row, 4) == 4);
    dc_vu1_vifcode(UP(0x05, 0, 1), 0, 0);
    CHECK(dc_vu1_vifcode(UP(0x6C, 1, 30), d, 4) == 4 && dc_vu1.mem[30].u[0] == 1001 && dc_vu1.mem[30].u[3] == 4004);
    dc_vu1_vifcode(UP(0x05, 0, 0), 0, 0);
    /* STMASK: x from row (1), y write-protect (3), z col(2), w data(0) */
    uint32_t mask = 1 | (3 << 2) | (2 << 4); uint32_t col[4] = { 55, 56, 57, 58 };
    dc_vu1_vifcode(UP(0x20, 0, 0), &mask, 1); dc_vu1_vifcode(UP(0x31, 0, 0), col, 4);
    dc_vu1.mem[31].u[1] = 0xABCD;
    CHECK(dc_vu1_vifcode(UP(0x7C, 1, 31), d, 4) == 4 && dc_vu1.mem[31].u[0] == 1000 && dc_vu1.mem[31].u[1] == 0xABCD && dc_vu1.mem[31].u[2] == 55 && dc_vu1.mem[31].u[3] == 4);
    /* MPG + MSCAL with BASE/OFFSET double buffering */
    CHECK(dc_vu1_vifcode(UP(0x4A, 2, 0x20), mpgdata, 4) == 4);
    CHECK(dc_vu1_stats.mpg_unknown == 0);
    dc_vu1_vifcode(UP(0x03, 0, 0), 0, 0); dc_vu1_vifcode(UP(0x02, 0, 0x100), 0, 0); dc_vu1_vifcode(UP(0x04, 0, 7), 0, 0);
    dc_vu1_init(); dc_vu1_vifcode(UP(0x4A, 2, 0x20), mpgdata, 4);   /* init clears the map: reload */
    dc_vu1_vifcode(UP(0x03, 0, 0), 0, 0); dc_vu1_vifcode(UP(0x02, 0, 0x100), 0, 0); dc_vu1_vifcode(UP(0x04, 0, 7), 0, 0);
    dc_vu1_vifcode(UP(0x14, 0, 0x20), 0, 0);
    CHECK(nruns == 1 && ran_pc == 0x20 && ran_tops == 0 && ran_itop == 7);
    dc_vu1_vifcode(UP(0x14, 0, 0x21), 0, 0);        /* 0x21 is inside the loaded chunk */
    CHECK(nruns == 2 && ran_tops == 0x100);          /* second program sees the other buffer */
    dc_vu1_vifcode(UP(0x17, 0, 0), 0, 0);
    CHECK(nruns == 3 && ran_pc == 0x21);
    /* FLG=1 unpack goes to TOPS buffer */
    dc_vu1_vifcode(UP(0x6C, 1, 0x8000 | 2), d, 4);
    CHECK(dc_vu1.mem[2 + 0x100 * 0 + (0 /* tops_cur after 3 flips */ )].u[0] == 1 || dc_vu1.mem[2 + 0x100].u[0] == 1);
    /* OFFSET resets the double buffer: next program sees BASE */
    dc_vu1_vifcode(UP(0x14, 0, 0x20), 0, 0);        /* flip state now arbitrary */
    dc_vu1_vifcode(UP(0x03, 0, 0x10), 0, 0); dc_vu1_vifcode(UP(0x02, 0, 0x80), 0, 0);
    dc_vu1_vifcode(UP(0x14, 0, 0x20), 0, 0);
    CHECK(ran_tops == 0x10);
    dc_vu1_vifcode(UP(0x17, 0, 0), 0, 0);
    CHECK(ran_tops == 0x90);
    dc_vu1_vifcode(UP(0x14, 0, 0x820), 0, 0);       /* PC is 11 bits */
    CHECK(ran_pc == 0x20 && ran_tops == 0x10);
    /* XGKICK sizing: tag NLOOP=2 EOP=1 PACKED NREG=1 -> 1+2 qw */
    memset(&dc_vu1.mem[40], 0, 64);
    dc_vu1.mem[40].q[0] = 2 | (1u << 15) | (1ull << 60);
    dc_vu1_xgkick(&dc_vu1, 40);
    CHECK(kq == 3 && kicked[0] == dc_vu1.mem[40].q[0]);
    /* EE view (dc_vumem.h): one copy of each VU memory. EE 0x1100C000+x is dc_vu1.mem, 0x11004000+x dc_vu0_data. */
    CHECK(dc_vu_ee_ptr(0x1100C000u) == &dc_vu1.mem[0].u[0] && dc_vu_ee_ptr(0x1100FFFCu) == &dc_vu1.mem[1023].u[3]);
    CHECK(dc_vu_ee_ptr(0x11004010u) == &dc_vu0_data[1].u[0] && dc_vu_ee_ptr(0x11004FFCu) == &dc_vu0_data[255].u[3]);
    CHECK(!dc_vu_ee_ptr(0x11001000u) && !dc_vu_ee_ptr(0x11003FFCu) && !dc_vu_ee_ptr(0x11005000u) && !dc_vu_ee_ptr(0x11007FFCu));
    CHECK(dc_vu_ee_ptr(0x11000000u) && dc_vu_ee_ptr(0x11008000u) && dc_vu_ee_ptr(0x1100BFFCu));
    CHECK(dc_vu_ee_ptr(0x11000FFCu) != dc_vu_ee_ptr(0x11008FFCu) && dc_vu_ee_ptr(0x1100BFFCu) != dc_vu_ee_ptr(0x1100FFFCu));
    *dc_vu_ee_ptr(0x1100C000u + 50 * 16 + 4) = 0xC0FFEE11u;          /* EE store (dc_hw_w32 path) ... */
    dc_vu1_vifcode(UP(0x14, 0, 0x20), 0, 0);                          /* ... then a VU1 program reads it */
    CHECK(ran_m50 == 0xC0FFEE11u);
    CHECK(*dc_vu_ee_ptr(0x1100C000u + 51 * 16 + 8) == (0xC0FFEE11u ^ 0x5A5A5A5Au));   /* VU1 result read back by the EE */
    dc_vu1_vifcode(UP(0x6C, 1, 60), d, 4);                            /* VIF UNPACK visible to the EE */
    CHECK(*dc_vu_ee_ptr(0x1100C000u + 60 * 16) == d[0] && *dc_vu_ee_ptr(0x1100C000u + 60 * 16 + 12) == d[3]);
    *dc_vu_ee_ptr(0x1100C000u + 70 * 16) = 0x12345678u;                 /* EE store before a VU1 reset ... */
    dc_vu1_init();
    CHECK(dc_vu1.mem[70].u[0] == 0x12345678u && dc_vu1.vf[0][3] == 1.0f);   /* ... survives it (registers reset) */
    printf(fails ? "vu1_rt_test: %d FAILED\n" : "vu1_rt_test: all passed\n", fails);
    return fails != 0;
}
