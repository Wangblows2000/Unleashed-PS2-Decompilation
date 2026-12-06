#include "common.h"
class UnkVirt_0040D830 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
struct Cnt { char pad[0x24]; int n; };
extern "C" f32 D_008709A8;
struct Sm { int a, b; };
extern "C" Sm D_00872C0C;
extern "C" int func_000E5A40();
extern "C" void func_000E1A70(int p, f32 f);
extern "C" void func_0040D8A0(void* self);
extern "C" UnkVirt_0040D830* func_000E5920();
extern "C" Cnt* func_000E65B0(void* p);
extern "C" void func_0040D920(void* self);
extern "C" void MLoad_vfunc03(void* self) {
    func_000E1A70(func_000E5A40(), D_008709A8);
    func_0040D8A0(self);
    func_000E5920()->v3(D_008709A8);
    func_000E65B0(&D_00872C0C)->n++;
    func_0040D920(self);
}
/* MLoad_vfunc03 was func_0040D830 (address 0x0040D830); evidence: analysis/naming/names.csv */
