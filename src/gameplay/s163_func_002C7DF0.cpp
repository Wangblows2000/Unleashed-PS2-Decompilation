#include "common.h"
struct Tag { Tag() {} };
struct V { int a; int n; int* d; };
extern "C" void func_002CCD00(V*, int*, int*, Tag);
extern "C" V* func_002C7DF0(V* t, V* o) {
    if (t != o) func_002CCD00(t, o->d, o->d + o->n, Tag());
    return t;
}
