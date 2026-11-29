#include "common.h"
extern "C" const u8 D_00872178 __attribute__((section(".sdata")));
extern "C" s32 func_00216E60(void* p);
extern "C" bool func_00445200(char* s) {
    if (D_00872178) {
        if (func_00216E60(s + 0x80C)) {
            if (*(u8*)(s + 0xA43) == 0) return true;
        }
    } else if (func_00216E60(s + 0x80C)) {
        return true;
    }
    return false;
}
