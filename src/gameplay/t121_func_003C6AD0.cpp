#include "common.h"
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00891130[];
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00891140[];
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 f);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00891120[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000D6BD0(unsigned);
void func_0031B570(void*);
void func_00305870(void*);
void func_002E4BF0(void*);
void func_000D8FB0(void*);
void func_000E1BB0(void*, s32);
void func_0029DFE0(void*, char*);
void DisplayerListArray_Create(void*);
void func_000E5300(void*);
void func_000E52F0(void*, s32);
void func_000E52E0(void*);
void func_00680470(u32);
extern char D_007A6CD8[];
}
#define MGR(NAME, D, G, OBJ, CT, DT, CH) \
static inline void* NAME() { \
    if (!D) { \
        if (!G) { \
            CT(OBJ); \
            func_00539F80(OBJ, (void*)DT, CH); \
            G = 1; \
        } \
        D = OBJ; \
    } \
    return D; \
}
MGR(MgrA, D_00872CC0, D_00872C34, D_00874C40, func_000E1670, func_000E16E0, D_00891130)
MGR(MgrB, D_00872C64, D_00872C54, D_008771D0, func_000D2F60, func_000D2F90, D_00891140)
MGR(MgrC, D_00872CD8, D_00872C48, D_00877120, TMainTask_Construct, TMainTask_Destruct, D_00891120)
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_0030A4A0 { public: char pad[4]; CC_0030A4A0(); };
class UnkVirt_003C6AD0 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10(); };
struct S { UnkVirt_003C6AD0* o; s16 x4; char p6[0xC - 6]; char oC[4]; char o10[8]; char o18[4]; CC_0030A4A0* p1C; char p20[8]; s32 x28; };
extern "C" S* func_003C6AD0(S* s, UnkVirt_003C6AD0* a) {
    s->o = a;
    func_0031B570(s->oC);
    func_00305870(s->o10);
    func_002E4BF0(s->o18);
    s->p1C = new CC_0030A4A0;
    func_000D8FB0(s->o);
    func_000E1BB0(MgrA(), 0);
    func_0029DFE0(s->o->v10(), D_007A6CD8);
    s->x4 = 0;
    DisplayerListArray_Create(MgrB());
    func_000E5300(MgrC());
    func_000E52F0(MgrC(), 2);
    func_000E52E0(MgrC());
    func_00680470(0xDEAD0CAB);
    s->x28 = 1;
    return s;
}
