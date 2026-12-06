#include "common.h"
extern "C" f32 D_008709A8;
struct G8 { char b[8]; };
extern "C" G8 D_00872C0C;
class R { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct Q { char p[0x24]; s32 n; };
extern "C" void* func_000E5A40(...);
extern "C" void func_000E1A70(void*, f32);
extern "C" void func_00216330(void*);
extern "C" R* func_000E5920(...);
extern "C" Q* func_000E65B0(void*);
extern "C" void func_00216440(void*);
extern "C" void MTitle_vfunc03(void* a) {
    func_000E1A70(func_000E5A40(), D_008709A8);
    func_00216330(a);
    func_000E5920()->v3(D_008709A8);
    Q* q = func_000E65B0(&D_00872C0C);
    q->n = q->n + 1;
    func_00216440(a);
}
/* MTitle_vfunc03 was func_002162C0 (address 0x002162C0); evidence: analysis/naming/names.csv */
