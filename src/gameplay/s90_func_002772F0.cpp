#include "common.h"
extern "C" {
void func_000F60E0(s32 a);
void func_000D9510(s32 a);
void func_000FCC00(void* a);
void func_000D2F60(void* p);
void func_000D2F90();
void func_00539F80(void* p, void* a, void* b);
void func_000D3120(void* p, int v);
}
class UnkVirt_002772F0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual s32 v7(); };
class UnkVirtB_002772F0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
struct S90Q { s32* f0; };
struct S90O { char p0[8]; char sub[0x10]; UnkVirtB_002772F0* f18; char p1c[0x14]; S90Q* f30; };
struct S90T { char p[0xC]; S90O* o; };
extern u8 D_008771D0[]; extern u8 D_00881250[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern UnkVirt_002772F0* D_00872CAC;
extern "C" void func_002772F0(S90T* t) {
    S90O* o = t->o;
    s32* p = o->f30->f0;
    s32 x = p ? *p : 0;
    if (x) {
        func_000F60E0(p ? *p : 0);
    }
    if (o->f30->f0) {
        func_000D9510(D_00872CAC->v7());
        func_000FCC00(o->f30->f0);
    }
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00881250);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    ((UnkVirtB_002772F0*)((char*)o + 8))->v1();
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00881250);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0x11);
}
