#include "common.h"
struct S { char p[0x1BC]; u16 a; u16 b; };
extern "C" bool func_00392B20(S* s, u16* v) {
    if (s->a == v[0] && s->b == v[1]) return true;
    return false;
}
