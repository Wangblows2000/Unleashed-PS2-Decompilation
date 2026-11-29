#include "common.h"
struct S4 { char pad[4]; s32 cur; };
extern "C" s32 D_00763100[][4];
extern "C" void func_002C0BE0(S4* s, s32 v, s32 z);
extern "C" void func_002C0F80(S4* s, s32 col, s32 n) {
    if (n == 0x5A) n = s->cur;
    if (n < 0 || n >= 0x5A) return;
    if (n >= 0x30) {
        n -= 0x30;
    } else if (n >= 6) {
        n -= 6;
    }
    func_002C0BE0(s, D_00763100[n / 6][col], 0);
}
