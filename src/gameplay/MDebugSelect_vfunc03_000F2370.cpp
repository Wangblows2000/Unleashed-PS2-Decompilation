#include "common.h"
class UnkVirt_000F2370 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
extern "C" int func_000E5A40(void*);
extern "C" int func_000E1A70(int, f32);
extern "C" UnkVirt_000F2370* func_000E5920();
struct Q8;
extern "C" int* func_000E65B0(Q8*);
extern "C" void func_000F2490(void*);
extern f32 D_008709A8;
struct Q8 { int a, b; };
extern Q8 D_00872C0C;
extern "C" void MDebugSelect_vfunc03(void* self) {
    func_000E1A70(func_000E5A40(self), D_008709A8);
    func_000E5920()->v3(D_008709A8);
    int* p = func_000E65B0(&D_00872C0C);
    p[9] = p[9] + 1;
    func_000F2490(self);
}
/* MDebugSelect_vfunc03 was func_000F2370 (address 0x000F2370); evidence: analysis/naming/names.csv */
