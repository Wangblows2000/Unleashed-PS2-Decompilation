#include "common.h"
extern "C" s32 func_002905C0(void* p);
extern "C" void func_00527A30(void* a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 func_00161A90(char* self, s32 a1, void* a2, s32 a3) {
    if (a1) {
        s32 r = func_002905C0(self + 0x20);
        func_00527A30(a2, *(s32*)(self + 4), r, *(s32*)(self + 0xF0), a3);
        return 1;
    }
    return 0;
}
