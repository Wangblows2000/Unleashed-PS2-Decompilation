#include "common.h"
class CC_0040D590 { public: CC_0040D590(); char pad[0x14]; };
class CC_00222DC0 { public: CC_00222DC0(); char pad[0x10]; };
class CC_000EA2A0 { public: CC_000EA2A0(); char pad[0x10]; };
class CO_000E9BA0_000E8710 {
public:
    char pad[0x8];
    CO_000E9BA0_000E8710(const void* p);
    ~CO_000E9BA0_000E8710();
};
class CO_000E9C70_000E9A10;
struct S;
extern "C" CO_000E9C70_000E9A10& func_000E9C00(CO_000E9C70_000E9A10*, void*);
extern "C" CO_000E9C70_000E9A10& func_000E9A80(CO_000E9C70_000E9A10*, const CO_000E9BA0_000E8710&);
class CO_000E9C70_000E9A10 {
public:
    char pad[0x18];
    CO_000E9C70_000E9A10();
    ~CO_000E9C70_000E9A10();
    CO_000E9C70_000E9A10& f(S* s);
    CO_000E9C70_000E9A10& g(const CO_000E9BA0_000E8710& x) { return func_000E9A80(this, x); }
};
class CC_003B3F00 { public: CC_003B3F00(const CO_000E9C70_000E9A10& x); char pad[0x54]; };
struct S { char pad[0x38]; s32 w38; char pad3c[4]; s32 w40; char pad44[0xC]; char* p50; };
extern "C" {
extern char D_007A6CD8[];
void func_000E5AD0(S*);
void func_000D8FB0(S*);
void* func_000E5A40();
void func_000E1750(void*);
void func_000E1BB0(void*, s32);
void func_000D61D0(s32);
void* func_000DECC0();
void func_0029DFE0(void*, char*);
void func_000D9180(S*);
void* func_000E59B0();
void DisplayerListArray_Create(void*);
s32 func_000FC820();
void* func_000E5920();
void func_000E5300(void*);
void func_000E52F0(void*, s32);
void func_0040D490(void*, CC_00222DC0*);
void func_0040D370(void*, CC_000EA2A0*);
void func_000EA170(void*, CC_003B3F00*);
void* func_000E77B0();
void func_001ED930(void*, CC_003B3F00*);
void* func_00364F90();
void func_00365180(void*);
void func_003651B0(void*, s32, s32);
}
inline CO_000E9C70_000E9A10& CO_000E9C70_000E9A10::f(S* s) { return func_000E9C00(this, s->p50); }
extern "C" void MLoad_vfunc00(S* self) {
    func_000E5AD0(self);
    func_000D8FB0(self);
    func_000E1750(func_000E5A40());
    func_000E1BB0(func_000E5A40(), 0);
    func_000D61D0(1);
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(self);
    self->w40 = 0;
    DisplayerListArray_Create(func_000E59B0());
    self->w38 = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    self->p50 = (char*)new CC_0040D590;
    func_0040D490(self->p50 + 8, new CC_00222DC0);
    func_0040D370(self->p50, new CC_000EA2A0);
    func_000EA170(self->p50 + 0x10, 0);
    CC_003B3F00* d = new CC_003B3F00(CO_000E9C70_000E9A10().f(self).g(CO_000E9BA0_000E8710(self->p50 + 8)));
    func_000EA170(self->p50 + 0x10, d);
    func_001ED930(func_000E77B0(), d);
    func_00365180(func_00364F90());
    func_003651B0(func_00364F90(), 4, 2);
}
/* MLoad_vfunc00 was func_0040D150 (address 0x0040D150); evidence: analysis/naming/names.csv */
