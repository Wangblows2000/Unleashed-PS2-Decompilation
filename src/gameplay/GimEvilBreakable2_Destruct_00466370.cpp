#include "common.h"
extern "C" u8 D_00859F70[];
extern "C" u8 D_00859FA0[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_00897E60[];
extern "C" s32 D_00873790;
extern "C" s8 D_0087378C;
extern "C" void func_000D6BF0(void*);
extern "C" void NNTexList_Destruct(void*, s32);
extern "C" void func_000FAF80(void*);
extern "C" void Gimmick_Destruct(void*, s32);
extern "C" void func_00466610(void*);
extern "C" void func_004667C0(void*);
extern "C" void func_004667E0(void*);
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
extern "C" char* GimEvilBreakable2_Destruct(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00859F70;
        *(void**)(t + 0x48) = D_00859FA0;
        func_004667E0(t);
        func_004667C0(t);
        func_00466610(t);
        if (*(u8*)(t + 0x170)) {
            if (D_00873790 > 0) {
                if (--D_00873790 == 0) {
                    func_000FAF80(D_00897E60);
                    D_0087378C = 0;
                }
                *(u8*)(t + 0x170) = 0;
            }
        }
        d1(t + 0x1D0);
        NNTexList_Destruct(t + 0x1B4, -1);
        Gimmick_Destruct(t, 0);
        if (flag > 0) {
            func_000D6BF0(t);
        }
    }
    return t;
}
/* GimEvilBreakable2_Destruct was func_00466370 (address 0x00466370); evidence: analysis/naming/names.csv */
