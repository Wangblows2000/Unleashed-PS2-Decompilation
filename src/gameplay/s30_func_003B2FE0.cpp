#include "common.h"
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
struct S { char pad[0x268]; char a[0x2C]; char b[1]; };
extern "C" int func_003B2FE0(S* s) {
    if (func_000FD610(s->b) && func_000FD720(s->b) && func_000FD610(s->a) && func_000FD720(s->a)) return 1;
    return 0;
}
