#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
extern S* D_00872C64;
extern s8 D_00872C54;
extern S D_008771D0;
extern W D_00891618;
extern "C" void func_000D2F60(S*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void func_000F6200(s32);
extern "C" void func_000D3120(S*, s32);
static inline s32 g(s32* p) { return p ? *p : 0; }
extern "C" void func_003FB1E0(u8* self) {
    s32* v1 = **(s32***)(self + 0x10);
    if (g(v1)) func_000F6200(g(v1));
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00891618);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
}
