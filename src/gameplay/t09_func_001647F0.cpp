#include "common.h"
struct It { char* p; };
struct Obj { char pad[0x20]; s32 on; char head[8]; char* end; };
extern "C" void func_001660F0(It* it);
extern "C" char* func_001647F0(Obj* s, s32* out) {
    if (!s->on) return 0;
    It it;
    It b, c, a;
    for (it.p = s->head; it.p != s->end; func_001660F0(&it)) {
        a.p = it.p;
        func_001660F0(&a);
        if (*(s32*)(a.p + 0x10)) {
            b.p = it.p;
            func_001660F0(&b);
            *out = *(s32*)(b.p + 0xC);
            c.p = it.p;
            func_001660F0(&c);
            return c.p + 0x10;
        }
    }
    *out = 0;
    return 0;
}
