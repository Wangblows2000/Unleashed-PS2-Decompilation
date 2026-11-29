#include "common.h"
struct Tag { Tag() {} };
struct S { u32 a; u32 b; u32 c; };
struct R { u32 w[3]; };
extern "C" void func_0034F970(S* s, u32 n);
extern "C" void func_0034F530(S* s, int a, int b, u32* f, u32* l, Tag t);
extern "C" S* func_0034F480(S* s, S* o) {
    if (!(o->a & 1)) {
        *(R*)s = *(R*)o;
    } else {
        for (unsigned i = 0; i < 3; i++) ((u32*)s)[i] = 0;
        func_0034F970(s, o->b);
        func_0034F530(s, 0, 0, (u32*)o->c, (u32*)o->c + o->b, Tag());
    }
    return s;
}
