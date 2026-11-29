#include "common.h"
struct T513750 { char pad[0x103]; u8 b; };
struct S513750 { char pad[0x50]; T513750* p; };
extern "C" bool func_00513750(S513750* s) {
    T513750* p = s->p;
    u32 v;
    if (p == 0) return false;
    v = p->b;
    return v == 1;
}
