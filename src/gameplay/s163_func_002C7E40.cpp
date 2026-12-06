#include "common.h"
struct Tag { Tag() {} };
struct E { char b[80]; };
struct V { int a; int n; E* d; };
extern "C" void StdVector_AssignRange_Elem50(V*, E*, E*, Tag);
extern "C" V* func_002C7E40(V* t, V* o) {
    if (t != o) StdVector_AssignRange_Elem50(t, o->d, o->d + o->n, Tag());
    return t;
}
