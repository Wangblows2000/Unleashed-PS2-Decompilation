#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u8 en; u8 p[3]; void* ptr; u32 d[6]; };
extern W19M D_00874A00;
extern W19B D_00881080;
extern W19M* D_00873264;
extern s8 D_00872C2C;
extern "C" void func_002C2510(W19M* m);
extern "C" void func_002C2570();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_002C5000(void* p, s32 id, s32 a, s32 b);
extern "C" void func_002677B0(u8* o) {
    s32 id = *(s32*)(o + 0x28); if (id < 0) return;
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00881080);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    if (D_00873264) { if (D_00873264->en) { if (D_00873264->ptr) func_002C5000(D_00873264->ptr, id, -1, -1); } } *(s32*)(o + 0x28) = -1;
}
