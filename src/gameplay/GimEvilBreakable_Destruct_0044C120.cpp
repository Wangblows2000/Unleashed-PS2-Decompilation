#include "common.h"
extern "C" u8 D_008597D0[];
extern "C" u8 D_00859800[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_00897BF0[];
extern "C" s32 D_00873700;
extern "C" s8 D_008736FC;
extern "C" void func_000D6BF0(void*);
extern "C" void NNTexList_Destruct(void*, s32);
extern "C" void NNModel_Destruct(void*, s32);
extern "C" void func_000FAF80(void*);
extern "C" void Gimmick_Destruct(void*, s32);
extern "C" void func_00448D70();
extern "C" void func_0044C320(void*);
extern "C" void func_0044C470(void*);
extern "C" void func_0044C490(void*);
inline void dv(char* p) {
    if (p) {
        *(void**)(p + 0xC) = D_0084A2C0;
    }
}
inline void d1(char* p) {
    if (p) {
        dv(p + 0x20);
    }
}
extern "C" char* GimEvilBreakable_Destruct(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_008597D0;
        *(void**)(t + 0x48) = D_00859800;
        func_0044C490(t);
        func_0044C470(t);
        func_0044C320(t);
        func_00448D70();
        if (*(u8*)(t + 0x170)) {
            if (D_00873700 > 0) {
                if (--D_00873700 == 0) {
                    func_000FAF80(D_00897BF0);
                    D_008736FC = 0;
                }
                *(u8*)(t + 0x170) = 0;
            }
        }
        d1(t + 0x1F0);
        NNTexList_Destruct(t + 0x1D4, -1);
        NNModel_Destruct(t + 0x1B4, -1);
        Gimmick_Destruct(t, 0);
        if (flag > 0) {
            func_000D6BF0(t);
        }
    }
    return t;
}
/* GimEvilBreakable_Destruct was func_0044C120 (address 0x0044C120); evidence: analysis/naming/names.csv */
