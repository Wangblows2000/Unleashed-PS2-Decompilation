#include "common.h"
class V {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
struct T { char p0[0x594]; s16 h594; };
struct S { void* vt; T* f4; };
extern "C" {
void func_000D85D0(S* s);
void* func_000D6BD0(unsigned int n);
T* func_004A9990(void* p);
void func_000D91A0(S* s, s32 n);
void func_000D8FB0(S* s);
void func_000E1670(void* p);
void func_000E16E0();
void func_000D2F60(void* p);
void func_000D2F90();
void TMainTask_Construct(void* p);
void TMainTask_Destruct();
void func_00539F80(void* o, void (*d)(), void* e);
void func_000E1750(void* p);
void func_000E1BB0(void* p, s32 n);
void func_0029DFE0(void* p, const char* s);
void DisplayerListArray_Create(void* p);
void func_000E5300(void* p);
void func_000E52F0(void* p, s32 n);
void func_000E52E0(void* p);
void func_00680470(u32 n);
extern u8 D_0085BC20[];
extern s32 D_0087C32C[];
extern s32 D_0087C334[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_00874C40[];
extern char D_008983E0[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern char D_008771D0[];
extern char D_008983F0[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern char D_00877120[];
extern char D_008983C0[];
extern char D_007A6CD8[];
}
static inline void* instA() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008983E0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void* instB() {
    if (D_00872C64 == 0) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_008983F0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline void* instC() {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_008983C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S* MClearResult_Construct(S* s) {
    func_000D85D0(s);
    s->vt = D_0085BC20;
    T* p = (T*)func_000D6BD0(0x5B4);
    if (p) p = func_004A9990(p);
    s->f4 = p;
    func_000D91A0(s, 0x1E);
    D_0087C32C[0] = D_0087C334[0];
    func_000D8FB0(s);
    D_0087C32C[0] = D_0087C334[0];
    func_000E1750(instA());
    func_000E1BB0(instA(), 0);
    func_0029DFE0(((V*)s)->v10(), D_007A6CD8);
    s->f4->h594 = 0;
    DisplayerListArray_Create(instB());
    func_000E5300(instC());
    func_000E52F0(instC(), 2);
    func_000E52E0(instC());
    func_00680470(0xDEAD0CAB);
    return s;
}
/* MClearResult_Construct was func_004AD1F0 (address 0x004AD1F0); evidence: analysis/naming/names.csv */
