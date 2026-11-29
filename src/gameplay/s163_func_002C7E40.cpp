#include "common.h"
struct Tag { Tag() {} };
struct E { char b[80]; };
struct V { int a; int n; E* d; };
extern "C" void func_002CC8E0(V*, E*, E*, Tag);
extern "C" V* func_002C7E40(V* t, V* o) {
    if (t != o) func_002CC8E0(t, o->d, o->d + o->n, Tag());
    return t;
}
