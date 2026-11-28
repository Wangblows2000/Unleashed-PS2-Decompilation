#include "common.h"
extern "C" void func_005483E0(char* self, s32 a1, s32 a2);
extern "C" void func_0025F080(char* self, s32 n) {
    u32 cap = *(u32*)(self + 0x8) & 0x3FFFFFFF;
    if ((s32)cap < n) {
        s32 nc = (n < (s32)(cap * 2)) ? (s32)(cap * 2) : n;
        func_005483E0(self, nc, 0x30);
    }
    *(s32*)(self + 0x4) = n;
}
