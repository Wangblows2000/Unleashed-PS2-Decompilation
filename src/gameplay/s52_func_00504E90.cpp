#include "common.h"
struct S { s32 f0, f4, f8, fC; u8 body[0x180]; u8 f190; char pad[0x230 - 0x191]; };
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
extern "C" void func_00505240(void* p);
extern S* D_00873C00;
extern "C" S* func_00504E90(void) {
    if (D_00873C00 == 0) {
        S* p = (S*)func_000D6BD0(0x230);
        if (p) {
            p->f0 = 0;
            p->f4 = 0;
            p->fC = 0;
            p->f8 = 0;
            D_00873C00 = p;
            p->f190 = 0;
            func_0067ECC8(p->body, 0, 0x180);
            func_00505240(p);
        }
        D_00873C00 = p;
    }
    return D_00873C00;
}
