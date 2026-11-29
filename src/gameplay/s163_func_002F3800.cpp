#include "common.h"
struct S { u16 a; u8 b; u8 c; S(const S& o) : a(o.a), b(o.b), c(o.c) {} };
extern "C" S func_002F3800(S* in) {
    S t(*in);
    ++in->c;
    return t;
}
