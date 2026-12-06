#include "common.h"
class UnkVirt_000E6A30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_0087C598[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_0087C5A8[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_0087C5B8[];
extern UnkVirt_000E6A30* D_00872CAC;
extern char D_007A6CD8[];
void func_00539F80(void* obj, void* dtor, void* chain);
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 f);
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_000D8FB0(void);
void func_000E1BB0(void* p, s32 a);
void func_000D61D0(s32 a);
void func_0029DFE0(void* p, const char* s);
void func_000D9180(void* p);
void DisplayerListArray_Create(void* p);
void func_000E5300(void* p);
void func_000E52E0(void* p);
}
static inline void* Get1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_0087C598);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void* Get2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_0087C5A8);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline void* Get3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_0087C5B8);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" void MTestHavok_vfunc00(void* p) {
    func_000D8FB0();
    func_000E1BB0(Get1(), 0);
    func_000D61D0(1);
    func_0029DFE0(D_00872CAC->v10(), D_007A6CD8);
    func_000D9180(p);
    DisplayerListArray_Create(Get2());
    func_000E5300(Get3());
    func_000E52E0(Get3());
}
/* MTestHavok_vfunc00 was func_000E6A30 (address 0x000E6A30); evidence: analysis/naming/names.csv */
