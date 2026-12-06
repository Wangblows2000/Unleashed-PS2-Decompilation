#include "common.h"
extern "C" {
extern void* D_00872CC0; extern s8 D_00872C34; extern u8 D_00874C40[]; extern u8 D_00891608[];
extern void* D_00872C64; extern s8 D_00872C54; extern u8 D_008771D0[]; extern u8 D_00891618[];
extern void* D_00872CD8; extern s8 D_00872C48; extern u8 D_00877120[]; extern u8 D_008915F8[];
extern char D_007A6CD8[];
void func_000E1670(void* p); void func_000E16E0(void* p, s32 f);
void func_000D2F60(void* p); void func_000D2F90(void* p, s32 f);
void TMainTask_Construct(void* p); void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000D6BD0(unsigned int n);
void func_0031B570(void* p);
void func_00305870(void* p);
void func_002E4BF0(void* p);
void func_000D8FB0(void* p);
void func_000E1BB0(void* m, s32 a);
void func_0029DFE0(void* p, char* s);
void DisplayerListArray_Create(void* m);
s32 func_000FC820();
void func_000E5300(void* m);
void func_000E52F0(void* m, s32 a);
void func_000E52E0(void* m);
void func_00680470(u32 seed);
}
#define MGR(NAME, P, G, O, CT, DT, CH) \
inline void* NAME() { \
    if (!P) { \
        if (!G) { \
            CT(O); \
            func_00539F80(O, (void*)DT, CH); \
            G = 1; \
        } \
        P = O; \
    } \
    return P; \
}
MGR(Mgr1, D_00872CC0, D_00872C34, D_00874C40, func_000E1670, func_000E16E0, D_00891608)
MGR(Mgr2, D_00872C64, D_00872C54, D_008771D0, func_000D2F60, func_000D2F90, D_00891618)
MGR(Mgr3, D_00872CD8, D_00872C48, D_00877120, TMainTask_Construct, TMainTask_Destruct, D_008915F8)
struct CC_0030A4A0 {
    char pad[4];
    CC_0030A4A0();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class UnkVirt_003FA960 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
struct Self {
    UnkVirt_003FA960* m0; s16 m4; char p0[0xC - 6]; char mC[4]; s32 m10; char m14[8]; char m1C[4]; CC_0030A4A0* m20; char p1[4]; s32 m28;
};
extern "C" Self* func_003FA960(Self* self, UnkVirt_003FA960* a) {
    self->m0 = a;
    func_0031B570(self->mC);
    func_00305870(self->m14);
    func_002E4BF0(self->m1C);
    self->m20 = new CC_0030A4A0;
    func_000D8FB0(self->m0);
    func_000E1BB0(Mgr1(), 0);
    func_0029DFE0(self->m0->v10(), D_007A6CD8);
    self->m4 = 0;
    DisplayerListArray_Create(Mgr2());
    self->m10 = func_000FC820();
    func_000E5300(Mgr3());
    func_000E52F0(Mgr3(), 2);
    func_000E52E0(Mgr3());
    func_00680470(0xDEAD0CAB);
    self->m28 = 3;
    return self;
}
