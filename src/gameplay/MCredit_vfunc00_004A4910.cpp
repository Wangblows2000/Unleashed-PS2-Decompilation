#include "common.h"
struct L { s32 f[6]; };
extern "C" void func_000E5AD0(void* a);
extern "C" void func_000D8FB0(void* a);
extern "C" void* func_000E5A40();
extern "C" void func_000E1750(void* a);
extern "C" void func_000E1BB0(void* a, s32 b);
extern "C" void func_000D61D0(s32 a);
extern "C" void* func_000DECC0();
extern "C" void func_0029DFE0(void* a, void* b);
extern "C" void func_000D9180(void* a);
extern "C" void* func_000E59B0();
extern "C" void DisplayerListArray_Create(void* a);
extern "C" void* func_000FC820();
extern "C" void* func_000E5920();
extern "C" void func_000E5300(void* a);
extern "C" void func_000E52F0(void* a, s32 b);
extern "C" void func_0023B930(void* a);
extern "C" void* func_004A4A10();
extern "C" void func_0023B9F0(void* a, void* b, s32 c);
extern "C" void func_0023B8E0(void* a, s32 b);
extern char D_007A6CD8[];
struct S { char p[4]; void* i4; char q[4]; s32 iC; };
extern "C" void MCredit_vfunc00(S* self) {
    L loc;
    func_000E5AD0(self);
    func_000D8FB0(self);
    func_000E1750(func_000E5A40());
    func_000E1BB0(func_000E5A40(), 0);
    func_000D61D0(7);
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(self);
    self->iC = 0;
    DisplayerListArray_Create(func_000E59B0());
    self->i4 = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    func_0023B930(&loc);
    loc.f[0] = 1;
    loc.f[1] = 0x200;
    loc.f[2] = 0x168;
    loc.f[5] = 3;
    func_0023B9F0(func_004A4A10(), &loc, 0xB);
    func_0023B8E0(&loc, -1);
}
/* MCredit_vfunc00 was func_004A4910 (address 0x004A4910); evidence: analysis/naming/names.csv */
