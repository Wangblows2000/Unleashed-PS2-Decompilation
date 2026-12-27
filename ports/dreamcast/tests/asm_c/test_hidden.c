/* Host test of src/platform/dc_hidden.c: test_hidden FILE (test_hidden.py): a table and cases with the answer worked out from what the table was made of. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "dc_hidden.h"
uint32_t dc_nncull_pic;
#define W(a) (*(uint32_t *)(uintptr_t)(a))
#define F(a) (*(float *)(uintptr_t)(a))
#define B(a) (*(uint8_t *)(uintptr_t)(a))
enum { CHIPS = 0x00D00000, OWN = 0x00C00000, FILE_ = 0x01000000 };
static uint32_t rd(FILE *f) { uint32_t v; if (fread(&v, 4, 1, f) != 1) { puts("short file"); exit(2); } return v; }
int main(int c, char **v) {
    if (mmap((void *)0x100000, 0x1F00000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    FILE *f = fopen(v[1], "rb"); if (!f) return 2;
    const uint32_t tables = rd(f); uint32_t cases = 0, hid = 0, whole = 0, bad = 0;
    for (uint32_t t = 0; t < tables; t++) {
        const uint32_t cubes = rd(f), size = rd(f), nm = rd(f), stage = rd(f);
        W(0x872CE8) = OWN; W(OWN + 0x5B0) = FILE_; memset((void *)(uintptr_t)FILE_, 0, 0x100000);
        W(FILE_) = 0x2E425543; W(FILE_ + 8) = cubes;
        if (size && fread((void *)(uintptr_t)(FILE_ + 0x20 + cubes * 0xA0), 1, size, f) != size) return 2;
        for (uint32_t i = 0; i < nm; i++) {      /* parts: letter, type, number */
            const uint32_t p = CHIPS + 0x200 * i;
            memset((void *)(uintptr_t)p, 0, 0x200); W(p + 0x1C) = 0x84B070; W(p + 0x4C) = rd(f); W(p + 0x50) = rd(f); W(p + 0x3C) = rd(f); W(p + 0x40) = ~0u; W(p + 0x194) = 1; B(p + 0x28) = 1; sprintf((char *)(uintptr_t)(p + 0x170), "stg%03u_o_A01", stage);
        }
        dc_nncull_pic++;
        for (uint32_t i = 0; i < nm; i++) dc_hid_part(CHIPS + 0x200 * i);      /* a first picture: the parts get known */
        while (cases < ~0u) {
            const uint32_t go = rd(f); if (!go) break;
            float e[3], R[9]; if (fread(e, 4, 3, f) != 3 || fread(R, 4, 9, f) != 9) return 2;
            const uint32_t off = rd(f), how = rd(f);        /* a part that is not on: which way */
            for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) F(0x87C1E0 + 16 * j + 4 * k) = R[3 * j + k];
            for (int k = 0; k < 3; k++) F(0x87C1E0 + 48 + 4 * k) = -(e[0] * R[k] + e[1] * R[3 + k] + e[2] * R[6 + k]);
            const uint32_t q = CHIPS + 0x200 * off; uint8_t keep[0x200];
            if (off != ~0u) { memcpy(keep, (void *)(uintptr_t)q, 0x200);
                if (how == 0) B(q + 0x28) = 0; else if (how == 1) W(q + 0x194) = 0; else if (how == 2) W(q + 0x1C) = 0; else if (how == 3) W(q + 0x24) = 1; else if (how == 4) W(q + 0x40) = 2; else if (how == 5) B(q + 0x175) ^= 1; else W(q + 0x3C) ^= 64; }
            if (go == 1) dc_nncull_pic++;            /* 2: another view in the same picture */
            for (uint32_t i = 0; i < nm; i++) {
                const uint32_t all = rd(f), lo = rd(f), hi = rd(f); if (i == off) continue;
                const int r = dc_hid_part(CHIPS + 0x200 * i); cases++;
                const int ok = all ? r == 1 : !r && dc_hid_cur[0] == lo && dc_hid_cur[1] == hi;
                if (!ok && bad++ < 5) printf("table %u part %u: %d %08x %08x, wanted %u %08x %08x\n", t, i, r, dc_hid_cur[0], dc_hid_cur[1], all, lo, hi);
                whole += all; hid += lo || hi;
            }
            dc_hid_end();
            if (off != ~0u) memcpy((void *)(uintptr_t)q, keep, 0x200);
        }
    }
    (void)c; printf("test_hidden: %u parts looked up, %u whole hidden, %u partly, %u wrong: %s\n", cases, whole, hid, bad, bad || !whole || !hid ? "FAIL" : "PASS");
    return bad || !whole || !hid;
}
