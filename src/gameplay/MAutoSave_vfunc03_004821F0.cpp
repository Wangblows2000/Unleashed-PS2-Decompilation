#include "common.h"
extern "C" f32 D_008709A8;
extern "C" int D_00872C0C;
class UnkVirt_004821F0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(f32 f);
};
extern "C" void* func_000E5A40();
extern "C" void func_000E1A70(void* p, f32 f);
extern "C" void func_00482260(void* p);
extern "C" UnkVirt_004821F0* func_000E5920();
extern "C" char* func_000E65B0(void* p);
extern "C" void func_00482370(void* p);
extern "C" void MAutoSave_vfunc03(void* t) {
    func_000E1A70(func_000E5A40(), D_008709A8);
    func_00482260(t);
    func_000E5920()->v3(D_008709A8);
    char* r = func_000E65B0(&D_00872C0C);
    *(int*)(r + 0x24) = *(int*)(r + 0x24) + 1;
    func_00482370(t);
}
/* MAutoSave_vfunc03 was func_004821F0 (address 0x004821F0); evidence: analysis/naming/names.csv */
