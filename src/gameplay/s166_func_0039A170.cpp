#include "common.h"
struct S { char p[0xC]; s32 n; };
extern "C" u32 func_0039A170(S* s) {
    s32 n = s->n;
    u32 sz = 0;
    sz += 0x28;
    sz += n * 0x40;
    sz += n * 0x78;
    sz += n * 0x78;
    return sz;
}
