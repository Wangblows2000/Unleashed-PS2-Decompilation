#include "common.h"
struct MgrE4 {
    s32 w0;
    char pad4[0x1A - 4];
    s16 h1A;
    void* vt1C;
    s32 w20;
    s32 w24;
};
struct TE4F70 {
    char pad0[0x18];
    s16 h18;
    char pad1A[0x20 - 0x1A];
    u16 h20;
    char pad22[0x74 - 0x22];
    f32 f74;
};
extern "C" MgrE4* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" s32 D_00877120[];
extern "C" void* D_0087713C[];
extern "C" s32 D_00877144[];
extern "C" s16 D_0087713A[];
extern "C" char D_0087C528[];
extern "C" char D_0087C2B0[];
extern "C" u8 D_0084A4F0[];
extern "C" s32 D_008709D0;
extern "C" u16 D_00873330;
extern "C" void* D_00872F48;
extern "C" void func_000E3020(void*, s32);
extern "C" s16 func_000E3060(void*, s32);
extern "C" void TObject_Construct(void*, s32);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void func_000E48A0(void*, f32);
extern "C" void func_001ED3A0(void*);
static inline MgrE4* mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TObject_Construct((MgrE4*)D_00877120, 0);
            D_0087713C[0] = D_0084A4F0;
            D_00877120[0] = D_008709D0;
            D_00877144[0] = 0;
            D_0087713A[0] = 0;
            func_00539F80((MgrE4*)D_00877120, (void*)TMainTask_Destruct, D_0087C528);
            D_00872C48 = 1;
        }
        D_00872CD8 = (MgrE4*)D_00877120;
    }
    return D_00872CD8;
}
extern "C" void TMainTask_UpdateAllPhases(TE4F70* s, f32 v) {
    s32 i;
    func_000E3020(D_0087C2B0, 1);
    s->f74 = v;
    s->h20 = D_00873330;
    for (i = 2; i <= 6; i++) func_000E48A0(func_000E5540(mgr(), i), s->f74);
    func_001ED3A0(D_00872F48);
    for (i = 7; i < 16; i++) func_000E48A0(func_000E5540(mgr(), i), s->f74);
    s->h18 = func_000E3060(D_0087C2B0, 1);
}
/* TMainTask_UpdateAllPhases was func_000E4F70 (address 0x000E4F70); evidence: analysis/naming/names.csv */
