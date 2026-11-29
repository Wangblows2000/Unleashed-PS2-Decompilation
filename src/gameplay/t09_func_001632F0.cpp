#include "common.h"
struct It { char* p; };
struct Obj { char pad[0x20]; s32 on; char head[8]; char* end; };
extern "C" void func_001660F0(It* it);
extern "C" void func_001634B0(Obj* s, char* e, f32 x, s32* v);
extern "C" void func_001632F0(Obj* s, f32 x) {
    if (!s->on) return;
    It it;
    s32 v;
    It c, b, a;
    it.p = s->head;
    while (it.p != s->end) {
        a.p = it.p;
        func_001660F0(&a);
        if (*(s32*)(a.p + 0x10)) {
            b.p = it.p;
            func_001660F0(&b);
            v = *(s32*)(b.p + 0x18);
            c.p = it.p;
            func_001660F0(&c);
            func_001634B0(s, c.p + 0x10, x, &v);
            return;
        }
        func_001660F0(&it);
    }
}
