#include "common.h"
extern "C" void* func_0047D8A0(void);
extern "C" void func_0047DBA0(void* a, s32 b);
extern "C" void func_0034E540(void* a);
extern "C" void* func_001ED970(void* a);
extern "C" void func_005152B0(void* a, s32 b);
extern "C" void func_00513B40(void* a, s32 b);
extern void* D_00873380;
extern void* D_00872F48;
struct O { char p[0x9C]; s8 f9C; char p1[2]; s8 f9F; };
extern "C" void func_0050BDC0(O* t) {
    func_0047DBA0(func_0047D8A0(), (s8)(t->f9C + t->f9F));
    func_0034E540(D_00873380);
    func_005152B0(func_001ED970(D_00872F48), 5);
    func_00513B40(t, 0xC);
}
