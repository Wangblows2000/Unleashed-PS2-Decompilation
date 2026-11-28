#include "common.h"
extern "C" u8* func_002E2A80();
extern "C" s32 func_000FD610(u8* p);
extern "C" s32 func_000FD720(u8* p);
extern "C" s32 func_002E20B0(u8** a0) {
    if (*(u32*)((*a0) + 0xC) != 0) {
        return 1;
    }
    u8* s0 = func_002E2A80();
    s32 r = func_000FD610(s0) != 0;
    if (r) {
        r = func_000FD720(s0) != 0;
    }
    return r;
}
