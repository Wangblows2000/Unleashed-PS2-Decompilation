#include "common.h"
struct S4 { char pad[4]; s32 cur; };
struct P6 { s32 v[6]; };
extern "C" s32 D_00763100[][4];
extern "C" void func_002C1140(S4* s, P6 p);
extern "C" void func_002C1070(S4* s, P6 p, s32 col, s32 n) {
    if (n == 0x5A) n = s->cur;
    if (n < 0 || n >= 0x5A) return;
    if (n >= 0x30) {
        n -= 0x30;
    } else if (n >= 6) {
        n -= 6;
    }
    p.v[0] = D_00763100[n / 6][col];
    func_002C1140(s, p);
}
