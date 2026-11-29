#include "common.h"
struct It { void* p; It(void* x) : p(x) {} };
struct V { u32 n; char b[4]; void* f8; };
static inline const u32& min_(const u32& a, const u32& b) { return (b < a) ? b : a; }
struct R { void* p; u32 x; };
static inline u32 minv(u32 b, u32 a) { return min_(b, a); }
extern "C" R func_002A32D0(V* o, u32 n);
extern "C" void func_002A2C20(V* t, void* p, It a, It b);
extern "C" V* func_0029F730(V* t, V* o) {
    if (t != o) {
        func_002A2C20(t, o->f8, func_002A32D0(o, minv(t->n, o->n)).p, It(o->b));
    }
    return t;
}
