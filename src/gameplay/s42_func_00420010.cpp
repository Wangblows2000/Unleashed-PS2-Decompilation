#include "common.h"
extern "C" s32 func_00420310(void* t, s32 a);
extern "C" s32 func_00420280(void* t, int k, u16 i);
extern "C" void func_00420010(char* t, int i, s32 a) {
    s32 r = func_00420310(t, a);
    if (func_00420280(t, 2, (u16)i)) {
        int j = (u16)i << 2;
        *(s32*)(j + (int)t + 0x180) = r;
    }
}
