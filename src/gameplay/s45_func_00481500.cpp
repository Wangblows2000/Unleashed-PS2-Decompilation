#include "common.h"
extern "C" f32 D_008709A8;
extern "C" int D_00872C0C;
class UnkVirt_00481500 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(f32 f);
};
extern "C" void* func_000E5A40();
extern "C" void func_000E1A70(void* p, f32 f);
extern "C" void func_00481570(void* p);
extern "C" UnkVirt_00481500* func_000E5920();
extern "C" char* func_000E65B0(void* p);
extern "C" void func_00481680(void* p);
extern "C" void MSaveMain_vfunc03(void* t) {
    func_000E1A70(func_000E5A40(), D_008709A8);
    func_00481570(t);
    func_000E5920()->v3(D_008709A8);
    char* r = func_000E65B0(&D_00872C0C);
    *(int*)(r + 0x24) = *(int*)(r + 0x24) + 1;
    func_00481680(t);
}
/* MSaveMain_vfunc03 was func_00481500 (address 0x00481500); evidence: analysis/naming/names.csv */
