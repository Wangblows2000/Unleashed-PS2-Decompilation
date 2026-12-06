#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
class UnkVirt_0068E720 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
extern S509 D_00874C40;
extern S509 D_008771D0;
extern S509 D_00877120;
extern W19B D_008B4010;
extern W19B D_008B4020;
extern W19B D_008B4030;
extern S509* D_00872CC0;
extern S509* D_00872C64;
extern S509* D_00872CD8;
extern s8 D_00872C34;
extern s8 D_00872C54;
extern s8 D_00872C48;
extern UnkVirt_0068E720* D_00872CAC;
extern "C" char D_007A6CD8[];
extern "C" void func_000D8FB0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_000E1670(S509*);
extern "C" void func_000E16E0();
extern "C" void func_000D2F60(S509*);
extern "C" void func_000D2F90();
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000E1BB0(S509*, s32);
extern "C" void func_0029DFE0(void* p, const char* s);
extern "C" void DisplayerListArray_Create(S509*);
extern "C" void func_000E5300(S509*);
extern "C" void func_000E52E0(S509*);
static inline S509* i1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008B4010);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
static inline S509* i2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_008B4020);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
static inline S509* i3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008B4030);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" void MChangeScreenModeSeq_vfunc00() {
    func_000D8FB0();
    func_000E1BB0(i1(), 0);
    func_0029DFE0(D_00872CAC->v10(), D_007A6CD8);
    DisplayerListArray_Create(i2());
    func_000E5300(i3());
    func_000E52E0(i3());
}
/* MChangeScreenModeSeq_vfunc00 was func_0068E720 (address 0x0068E720); evidence: analysis/naming/names.csv */
