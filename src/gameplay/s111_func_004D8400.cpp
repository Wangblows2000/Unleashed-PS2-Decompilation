#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" s32 func_00278830(void*, s32);
extern "C" void func_000D9720(void*, s32, u32, s32, s32);
extern "C" void func_000D9B00(void*, s32, void*, u32, s32);
extern "C" void func_000D9580(void*, void*, u32, s32);
extern "C" void func_004D8400(char* s) {
    if (*(s32*)(s + 0x6DC) != 0) {
        if (*(s32*)(s + 0x6E8) != 0) {
            u32 k;
            func_000D9530(s + 0x4B0);
            if (func_00278830(s, 1) != 0) {
                k = 0x80000000;
                func_000D9720(s + 0x650, *(s32*)(s + 0xE8), k, 0, 1);
            } else {
                k = 0x80000000;
                func_000D9B00(s + 0x650, *(s32*)(s + 0xE8), s + 0x6D0, k, 0);
            }
            func_000D9530(s + 0x830);
            func_000D9580(s + 0x690, s + 0x6F0, k, 0);
        }
    }
}
