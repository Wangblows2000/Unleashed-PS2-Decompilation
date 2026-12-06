#include "common.h"
extern "C" u8 D_008546D0[], D_00854700[], D_008869A0[];
extern "C" s32 D_00873360;
extern "C" s8 D_0087335C;
extern "C" void func_000FAF80(void* p);
extern "C" void func_00216D00(void* p, int n);
extern "C" void func_000D2850(void* p, int n);
extern "C" void func_00222E30(void* p, int n);
extern "C" void func_0010BA90(void* p, int n);
extern "C" void TObject_Destruct(void* p, int n);
extern "C" void func_000D6BF0(void* p);
extern "C" char* func_0033B070(char* t, short flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_008546D0;
        *(void**)(t + 0x48) = D_00854700;
        if (*(u8*)(t + 0x1F0)) {
            if (D_00873360 > 0) {
                D_00873360 = D_00873360 - 1;
                if (D_00873360 == 0) {
                    func_000FAF80(D_008869A0);
                    D_0087335C = 0;
                }
                *(u8*)(t + 0x1F0) = 0;
            }
        }
        *(u16*)(*(char**)(t + 0x1D4) + 4) |= 1;
        func_00216D00(t + 0x1D8, -1);
        func_00216D00(t + 0x1BC, -1);
        func_00216D00(t + 0x1A4, -1);
        func_00216D00(t + 0x18C, -1);
        func_000D2850(t + 0x160, -1);
        func_00222E30(t + 0x150, -1);
        func_0010BA90(t + 0x20, 0);
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
