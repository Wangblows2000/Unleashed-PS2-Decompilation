#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" char D_007A6CD8[];
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*, s32);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*, s32);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00881240[];
extern "C" void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00881250[];
extern "C" void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00881260[];
static inline void* Mgr1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00881240);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void* Mgr2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00881250);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline void* Mgr3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00881260);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
class UnkVirt_00275BE0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
struct Obj {
    UnkVirt_00275BE0* p0; u16 h4; char pad6[2]; char m8[0x14]; s32 n1C; s32 n20; s32 n24; s32 n28; s32 n2C;
    s32 n30; s32 n34[3]; u8 v40[0x10]; char m50[4]; char m54[4];
};
extern "C" void FadeAdaptor_Construct(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_002E1E10(void* p);
extern "C" void func_0030A4A0(void* p);
extern "C" void func_000D8FB0(void* p);
extern "C" void func_000E1BB0(void* m, s32 a);
extern "C" void func_0029DFE0(void* p, const char* s);
extern "C" void DisplayerListArray_Create(void* m);
extern "C" s32 func_000FC820();
extern "C" void func_000E5300(void* m);
extern "C" void func_000E52F0(void* m, s32 a);
extern "C" void func_000E52E0(void* m);
extern "C" void func_00680470(u32 s);
extern "C" Obj* CVector_Construct32(Obj* self, UnkVirt_00275BE0* a) {
    self->p0 = a;
    FadeAdaptor_Construct(self->m8);
    self->n1C = 0;
    self->n20 = 0;
    self->n24 = 0;
    self->n28 = 0;
    self->n2C = 0;
    s32* p = self->n34;
    for (u32 i = 0; i < 3; i++) p[i] = 0;
    *(u8**)(self->v40 + 0xC) = D_0084A2C0;
    func_001F94C0(self->v40);
    func_002E1E10(self->m50);
    func_0030A4A0(self->m54);
    func_000D8FB0(self->p0);
    func_000E1BB0(Mgr1(), 0);
    func_0029DFE0(self->p0->v10(), D_007A6CD8);
    self->h4 = 0;
    DisplayerListArray_Create(Mgr2());
    self->n30 = func_000FC820();
    func_000E5300(Mgr3());
    func_000E52F0(Mgr3(), 2);
    func_000E52E0(Mgr3());
    func_00680470(0xDEAD0CAB);
    return self;
}
/* CVector_Construct32 was func_00275BE0 (address 0x00275BE0); evidence: analysis/naming/names.csv */
