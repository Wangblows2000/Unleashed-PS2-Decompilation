#include "common.h"
extern "C" s32 func_004683B0(void* p);
extern "C" s32 func_004682D0(void* p);
extern "C" void* func_0047D8A0();
extern "C" void func_0047DAA0(void* p);
extern "C" void func_000FD460(void* a, int b, int c, int d, int e);
extern "C" void func_00468340(char* p) {
    if (func_004683B0(p) == 0) {
        s32 r = func_004682D0(p);
        func_0047DAA0(func_0047D8A0());
        func_000FD460(p + 0x220, r + 4, 9, 1, 0);
    }
}
