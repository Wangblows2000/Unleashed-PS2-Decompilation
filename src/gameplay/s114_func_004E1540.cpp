#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct R { char pad0[4]; int tag; char pad1[8]; int val; char pad2[0xC]; C_0084A2C0 m; char pad3[0x20]; };
extern u8 D_007C2DD0[];
extern "C" int func_00164070();
extern "C" R func_00266320(int);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_004E1540(char* self) {
    R r = func_00266320(func_00164070());
    if (r.tag == 15) *(int*)(self + 0x5C) = r.val;
    else *(int*)(self + 0x5C) = 0;
    func_000DB420(self + 0x60, D_007C2DD0);
    func_000DB420(self + 0x70, D_007C2DD0);
    func_000DB420(self + 0x80, D_007C2DD0);
    *(int*)(self + 0x90) = 0;
}
