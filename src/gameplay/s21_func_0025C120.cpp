#include "common.h"
extern "C" s32 func_0025B420(s32 a);
struct S25C120 { char pad[0xC]; s32 fc; s32 f10; };
struct A25C120 { char pad[8]; u32 flags; };
extern "C" void func_0025C120(S25C120* s, A25C120* a) {
    u32 fl = a->flags;
    if (fl & 0x1000) {
        s->f10 = s->f10 - 1;
        if (s->f10 < 0) {
            s->f10 = func_0025B420(s->fc) - 1;
        }
    } else if (fl & 0x4000) {
        s32 n = s->f10 + 1;
        s->f10 = n;
        if (!(n < func_0025B420(s->fc))) {
            s->f10 = 0;
        }
    }
}
