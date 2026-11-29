#include "common.h"
extern "C" s32 func_0053B900();
extern "C" void func_006584E0(int a);
extern "C" void func_0067ECC8(void* a, int b, int c);
extern "C" void func_00539FB0(void* a, void* b, int c, int d);
extern "C" s32 func_0053B870(void* unused, char* o) {
    s32 r = 0;
    s32 n = func_0053B900();
    if (n > 0) {
        r = *(s32*)(o + 0x14);
        func_006584E0(0);
        func_006584E0(2);
        if (r != 0) func_0067ECC8(o + n, 0, r);
        func_00539FB0(*(void**)(o + 0x18), *(void**)(o + 0x1C), 0, 0);
        r = 1;
    }
    return r;
}
