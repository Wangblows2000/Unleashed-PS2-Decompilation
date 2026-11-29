#include "common.h"
extern "C" void func_000D2990(void*, void*, s32, void*, s32);
extern "C" u8 D_007676F0[];
extern "C" u8 D_00767700[];
extern "C" u8 D_00767710[];
extern "C" u8 D_00767720[];
extern "C" u8 D_00767730[];
extern "C" u8 D_00767740[];
extern "C" void func_004D5650(char* s, u8 b) {
    if (b == 0) {
        func_000D2990(s + 0x20, s, 0xC, D_007676F0, 1000);
        func_000D2990(s + 0x4C, s, 0xD, D_00767700, 1000);
        func_000D2990(s + 0x78, s, 0xE, D_00767710, 1000);
    } else {
        func_000D2990(s + 0x20, s, 7, D_00767720, 1000);
        func_000D2990(s + 0x4C, s, 8, D_00767730, 1000);
        func_000D2990(s + 0x78, s, 9, D_00767740, 1000);
    }
}
