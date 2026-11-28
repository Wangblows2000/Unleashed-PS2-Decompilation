#include "common.h"
extern "C" void func_00178640(void* a, s32 b);
extern "C" void func_00183660(u8* a);
extern "C" s32 func_00186660(u8* a) {
    s32 r;
    if (a[0x284] != 0) {
        func_00178640(a + 0x120, 9);
        func_00183660(a);
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
