#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" {
void func_000E1670(void*);
void func_000E16E0(void*, s32);
void func_000E1750(void*);
void func_000E1BB0(void*, s32);
void func_000D2F60(void*);
void func_000D2F90(void*, s32);
void DisplayerListArray_Create(void*);
void TMainTask_Construct(void*);
void TMainTask_Destruct(void*, s32);
void func_000E5300(void*);
void func_000E52F0(void*, s32);
void func_000E52E0(void*);
void func_00680470(u32);
void func_000D8FB0(void*);
void func_0029DFE0(void*, void*);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_008984E0[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_008984F0[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00898500[];
extern u8 D_007A6CD8[];
}
static inline void* Mgr1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_008984E0);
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
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_008984F0);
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
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00898500);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct CC_004C0AE0 {
    char pad[0xE0]; s16 m38; char pad3A[2];
    CC_004C0AE0(void* o);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CC_000D85D0 {
public:
    CC_000D85D0();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
class MNextStageSelect : public CC_000D85D0 {
public:
    CC_004C0AE0* m4;
    MNextStageSelect();
};
MNextStageSelect::MNextStageSelect() {
    m4 = new CC_004C0AE0(this);
    func_000D8FB0(this);
    func_000E1750(Mgr1());
    func_000E1BB0(Mgr1(), 0);
    func_0029DFE0(v10(), D_007A6CD8);
    m4->m38 = 0;
    DisplayerListArray_Create(Mgr2());
    func_000E5300(Mgr3());
    func_000E52F0(Mgr3(), 2);
    func_000E52E0(Mgr3());
    func_00680470(0xDEAD0CAB);
}
