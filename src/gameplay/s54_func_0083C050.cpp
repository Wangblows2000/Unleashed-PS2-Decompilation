#include "common.h"
extern "C" s32 D_008731A0;
extern "C" s32 D_008731A4;
extern "C" s8 D_008731A8;
extern "C" s8 D_008731AC;
extern "C" char D_008854E0[];
extern "C" char D_008854F0[];
extern "C" void func_002A6990();
extern "C" void func_002A6880();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083C050() {
    if (!D_008731A8) {
        D_008731A0 = 0;
        func_00539F80(&D_008731A0, func_002A6990, D_008854E0);
        D_008731A8 = 1;
    }
    if (!D_008731AC) {
        D_008731A4 = 0;
        func_00539F80(&D_008731A4, func_002A6880, D_008854F0);
        D_008731AC = 1;
    }
}
