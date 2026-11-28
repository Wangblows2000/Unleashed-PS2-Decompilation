#include "common.h"
extern "C" void func_000FD460(char*, s32, s32, s32, s32);
extern "C" void func_006819D8(char*, s32);
extern "C" s32 func_0068E3D0(char* p, s32 a, s32 b) {
    if (!*(s32*)(p + 0x30)) {
        func_000FD460(p, a, 0xB, 0, 0);
        func_006819D8(p + 0x34, b);
        *(s32*)(p + 0x30) = 1;
        return 1;
    }
    return 0;
}
