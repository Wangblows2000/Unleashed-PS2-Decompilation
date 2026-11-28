#include "common.h"
struct A { char pad[0xDC8]; int a; char pad2[5]; u8 b; };
extern "C" int func_001E2B90(A*);
extern "C" u8 func_001D8950(A* a) {
    if (func_001E2B90(a) || a->a) return a->b;
    return 0;
}
