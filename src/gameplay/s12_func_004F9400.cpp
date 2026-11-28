#include "common.h"
struct S12L { char pad[0xB0]; void (*fn)(); };
extern "C" int func_004F9400(S12L* s, void (*f)()) {
    if (s->fn) return 0;
    s->fn = f;
    return 1;
}
