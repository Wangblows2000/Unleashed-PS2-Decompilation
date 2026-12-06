// near miss: 29/34 (-O4,p), else path: bnel+sll vs bne+li 0x10 in a0
#include "common.h"
extern "C" s32 D_00873E48;

struct E_00528370 {
    char pad[0x3C];
    s32 size;
    char pad2[0xC];
    u32 flags;
};

struct L_00528370 {
    s32 n;
    E_00528370* e;
};

static inline s32 hs(s32 b, s32 n, s32 m) {
    s32 r = b;
    r += n * m;
    return r;
}

extern "C" s32 func_00528370(L_00528370* l) {
    E_00528370* e = l->e;
    s32 total = 0;
    s32 cnt = 0;
    for (s32 i = 0; i < l->n; i++, e++) {
        if (!(e->flags & 0x600)) {
            total += e->size;
        }
        cnt++;
    }
    s32 hdr;
    if (D_00873E48 == 1) {
        hdr = hs(0x40, cnt + 1, 16);
    } else {
        hdr = hs(0x10, cnt, 4);
    }
    return ((hdr + 0x3F) & ~0x3F) + total;
}
