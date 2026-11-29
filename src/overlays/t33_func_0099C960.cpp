#include "common.h"
struct S { u8 p0[0x50]; s32 u50; u32 u54; u32 u58; u32 u5C; };
extern "C" u32 func_00680488(void);
extern "C" void func_0099CA20(S*, s32);
inline u32 rnd(S* s) {
    u32 n = s->u58;
    if (n - 1 != 0) return func_00680488() % (s->u58 - 1) + 1;
    return n;
}
extern "C" void func_0099C960(S* s) {
    if (s->u50 != 0) {
        u32 n = rnd(s);
        if (s->u54 < s->u5C + n) {
            n = s->u54 - s->u5C;
            s->u50 = 0;
        }
        for (u32 i = 0; i < n; i++) {
            func_0099CA20(s, 0);
            s->u5C++;
        }
    }
}
