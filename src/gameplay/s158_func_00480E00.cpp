#include "common.h"
extern "C" void func_000E5AD0();
extern "C" void func_000D8FB0(void*);
extern "C" void* func_000E5A40();
extern "C" void func_000E1750(void*);
extern "C" void func_000E1BB0(void*, int);
extern "C" void func_000D61D0(int);
extern "C" void* func_000DECC0();
extern "C" void func_0029DFE0(void*, void*);
extern "C" void func_000D9180(void*);
extern "C" void* func_000E59B0();
extern "C" void* DisplayerListArray_Create(void*);
extern "C" s32 func_000FC820();
extern "C" void* func_000E5920();
extern "C" void func_000E5300(void*);
extern "C" void func_000E52F0(void*, int);
extern "C" void* func_000E65B0(void*);
extern "C" s32 func_002C0660(void*, int);
extern "C" void func_00481160(void*, void*);
extern "C" void func_00481040(void*, void*);
extern "C" void func_000EA170(void*, void*);
extern "C" void* func_000E77B0();
extern "C" void func_001ED930(void*, void*);
extern "C" void* func_00364F90();
extern "C" void func_00365180(void*);
extern "C" void func_003651B0(void*, int, int);
extern "C" char D_007A6CD8[];
extern "C" s32 D_0087260C;
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00481260 { public: char pad[0x14]; CC_00481260(); };
class CC_00222DC0 { public: char pad[0x10]; CC_00222DC0(); };
class CC_000EA2A0 { public: char pad[0x10]; CC_000EA2A0(); };
class CC_003B3F00 { public: char pad[0x54]; CC_003B3F00(void*); };
class CO_000E9BA0_000E8710 { public: char pad[8]; CO_000E9BA0_000E8710(void*); ~CO_000E9BA0_000E8710(); };
class CO_000E9C70_000E9A10 { public: char pad[0x18]; CO_000E9C70_000E9A10(); ~CO_000E9C70_000E9A10(); };
extern "C" void* func_000E9C00(const CO_000E9C70_000E9A10&, void*);
extern "C" void* func_000E9A80(void*, const CO_000E9BA0_000E8710&);
struct T { char pad[0x38]; void* a38; char p1[4]; s32 a40; char p2[0xC]; char* a50; };
extern "C" void MSaveMain_vfunc00(T* s) {
    func_000E5AD0();
    func_000D8FB0(s);
    func_000E1750(func_000E5A40());
    func_000E1BB0(func_000E5A40(), 0);
    func_000D61D0(1);
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(s);
    s->a40 = 0;
    DisplayerListArray_Create(func_000E59B0());
    s->a38 = (void*)func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    if (func_002C0660(func_000E65B0(&D_0087260C), 0x14)) {
        s->a50 = (char*)new CC_00481260;
        func_00481160(s->a50 + 8, new CC_00222DC0);
        func_00481040(s->a50, new CC_000EA2A0);
        func_000EA170(s->a50 + 0x10, 0);
        CC_003B3F00* t = new CC_003B3F00(func_000E9A80(func_000E9C00(CO_000E9C70_000E9A10(), s->a50), CO_000E9BA0_000E8710(s->a50 + 8)));
        func_000EA170(s->a50 + 0x10, t);
        func_001ED930(func_000E77B0(), t);
    }
    func_00365180(func_00364F90());
    func_003651B0(func_00364F90(), 5, 2);
}
