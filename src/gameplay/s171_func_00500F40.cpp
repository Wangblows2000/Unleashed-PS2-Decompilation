#include "common.h"
struct S500F40 { char pad[0x36]; u16 h; char pad2[0x128 - 0x38]; u64 a; char pad3[0x2B0 - 0x130]; u64 b; char pad4[0x420 - 0x2B8]; u64 c; };
extern "C" void func_00500F40(S500F40* s, u32 id) {
    if (s->h == 0) {
        u64 v = (u64)id | ((u64)0x3F800000 << 32);
        s->b = v;
        s->c = v;
    } else {
        s->a = (u64)id | ((u64)0x3F800000 << 32);
    }
}
