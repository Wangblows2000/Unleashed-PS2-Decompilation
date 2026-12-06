#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00885E90[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void* func_000D6BD0(u32 n);
extern "C" s32 func_000E5540(void* m, s32 id);
extern "C" void* CVector_Construct51(void* p, s32 r);
static inline void* t62_inst() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00885E90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" void* func_002F88D0() {
    void* p;
    if ((p = func_000D6BD0(0x13D0)) != 0) {
        p = CVector_Construct51(p, func_000E5540(t62_inst(), 9));
    }
    return p;
}
