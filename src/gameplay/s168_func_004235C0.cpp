#include "common.h"
struct S { char pad[4]; u8 a : 1; u8 b : 1; u8 c : 1; u8 d : 1; };
extern "C" int func_004235C0(S* s) {
    if (s->b || s->c || s->d) return 1;
    return 0;
}
