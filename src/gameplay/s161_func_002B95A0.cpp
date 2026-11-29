#include "common.h"
struct P8 { s32 a, b; };
struct Tag { Tag() {} };
struct Vec { s32 x; s32 n; P8* p; };
extern "C" void func_002BC8C0(Vec* v, P8* b, P8* e, Tag t);
extern "C" Vec* func_002B95A0(Vec* s, Vec* o) {
    if (s != o) func_002BC8C0(s, o->p, o->p + o->n, Tag());
    return s;
}
