#include "common.h"
struct S { char pad[0x2D]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; };
extern "C" int func_0046C7B0(S* s) {
    if (s->b2 || s->b1) return 1;
    return 0;
}
