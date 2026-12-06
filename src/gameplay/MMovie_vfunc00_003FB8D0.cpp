#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
extern S* D_00873264;
extern s8 D_00872C2C;
extern S D_00874A00;
extern W D_00891638;
extern "C" void func_000D61D0(s32);
extern "C" void func_002C2510(S*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void func_002C1FC0(s32, s32, s32);
extern "C" void func_000D93F0();
extern "C" void func_000D91A0(void*, s32);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_003FA960(void*, void*);
extern "C" s32 func_00364F90();
extern "C" s32 func_0036CC60(s32);
extern "C" s32 func_0040E580();
extern "C" void func_0040E650(s32, s32);
extern "C" void func_0036BAB0(s32);
extern "C" void MMovie_vfunc00(u8* self) {
    func_000D61D0(7);
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00891638);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    func_002C1FC0(D_00873264->d[2], 9, 0);
    func_000D93F0();
    func_000D91A0(self, 0x1E);
    void* p = func_000D6BD0(0x2C);
    if (p) p = func_003FA960(p, self);
    *(void**)(self + 0xC) = p;
    s32 h = func_0036CC60(func_00364F90());
    *(s16*)(self + 0x10) = h;
    func_0040E650(func_0040E580(), 0);
    func_0036BAB0(func_00364F90());
}
/* MMovie_vfunc00 was func_003FB8D0 (address 0x003FB8D0); evidence: analysis/naming/names.csv */
