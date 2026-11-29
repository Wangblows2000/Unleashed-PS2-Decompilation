#include "common.h"
struct Blk { Blk* a; Blk* b; s32 c; s32 d; u32 size; };
extern void* D_00873BD4;
extern Blk* D_00873BD8;
extern Blk* D_00873BDC;
extern u32 D_00873BE0;
extern "C" u32 func_00501260();
extern "C" void* func_0067DDF8(u32 align, u32 size);
inline void init(Blk* h, u32 sz) {
    if (h) {
        D_00873BD8 = h;
        h->a = 0;
        D_00873BD8->b = 0;
        D_00873BD8->c = 0;
        D_00873BD8->d = 0;
        D_00873BD8->size = sz;
        D_00873BDC = D_00873BD8;
    }
}
extern "C" bool func_005017F0() {
    while (D_00873BD4 == 0) {
        u32 sz = func_00501260();
        if (!sz) break;
        while (!D_00873BD4) {
            sz -= 0x10000;
            D_00873BD4 = func_0067DDF8(0x40, sz);
        }
        D_00873BE0 = sz;
        if (D_00873BD4) init((Blk*)D_00873BD4, sz);
        break;
    }
    return D_00873BD4 != 0;
}
