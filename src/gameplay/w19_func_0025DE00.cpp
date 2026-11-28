#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_008771D0;
extern W19B D_00881010;
extern W19M* D_00872C64;
extern s8 D_00872C54;
extern "C" void func_000D2F60(W19M* m);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_0025D1E0(void* p); extern "C" void func_000D3120(W19M* m, s32 a);
extern "C" void func_0025DE00(u8* o) {
    func_0025D1E0(*(void**)(o + 4));
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00881010);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    func_000D3120(D_00872C64, 0x11);
}
