#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CC_00481260 { CC_00481260(); char pad[0x14]; };
struct CC_00222DC0 { CC_00222DC0(); char pad[0x10]; };
struct CC_000EA2A0 { CC_000EA2A0(); char pad[0x10]; };
struct CC_003B3F00 { CC_003B3F00(int); char pad[0x54]; };
struct CO_000E9BA0_000E8710 { CO_000E9BA0_000E8710(void*); ~CO_000E9BA0_000E8710(); char pad[0x8]; };
struct CO_000E9C70_000E9A10 { CO_000E9C70_000E9A10(); ~CO_000E9C70_000E9A10(); char pad[0x18]; };
extern "C" void func_000E5AD0(void*);
extern "C" void func_000D8FB0(void*);
extern "C" void* func_000E5A40();
extern "C" void func_000E1750(void*);
extern "C" void func_000E1BB0(void*, int);
extern "C" void func_000D61D0(int);
extern "C" void* func_000DECC0();
extern "C" void func_0029DFE0(void*, const char*);
extern "C" void func_000D9180(void*);
extern "C" void* func_000E59B0();
extern "C" void DisplayerListArray_Create(void*);
extern "C" int func_000FC820();
extern "C" void* func_000E5920();
extern "C" void func_000E5300(void*);
extern "C" void func_000E52F0(void*, int);
extern "C" void* func_000E65B0(void*);
extern "C" int func_002C0660(void*, int);
extern "C" void func_00481160(void*, CC_00222DC0*);
extern "C" void func_00481040(void*, CC_000EA2A0*);
extern "C" void func_000EA170(void*, void*);
extern "C" void* func_000E9C00(const CO_000E9C70_000E9A10&, void*);
extern "C" int func_000E9A80(void*, const CO_000E9BA0_000E8710&);
extern "C" void* func_000E77B0();
extern "C" void func_001ED930(void*, void*);
extern "C" void* func_00364F90();
extern "C" void func_00365180(void*);
extern "C" void func_003651B0(void*, int, int);
extern "C" char D_007A6CD8[];
extern "C" int D_00872C0C;
struct S48 { char pad[0x38]; int x38; char pad3C[4]; int x40; char pad44[0xC]; char* x50; };
extern "C" void MSaveMain_vfunc00(S48* self) {
    func_000E5AD0(self);
    func_000D8FB0(self);
    func_000E1750(func_000E5A40());
    func_000E1BB0(func_000E5A40(), 0);
    func_000D61D0(1);
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(self);
    self->x40 = 0;
    DisplayerListArray_Create(func_000E59B0());
    self->x38 = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    if (func_002C0660(func_000E65B0(&D_00872C0C), 0x14)) {
        self->x50 = (char*)new CC_00481260;
        func_00481160(self->x50 + 8, new CC_00222DC0);
        func_00481040(self->x50, new CC_000EA2A0);
        func_000EA170(self->x50 + 0x10, 0);
        CC_003B3F00* p = new CC_003B3F00(func_000E9A80(func_000E9C00(CO_000E9C70_000E9A10(), self->x50), CO_000E9BA0_000E8710(self->x50 + 8)));
        func_000EA170(self->x50 + 0x10, p);
        func_001ED930(func_000E77B0(), p);
    }
    func_00365180(func_00364F90());
    func_003651B0(func_00364F90(), 5, 2);
}
/* MSaveMain_vfunc00 was func_00480E00 (address 0x00480E00); evidence: analysis/naming/names.csv */
