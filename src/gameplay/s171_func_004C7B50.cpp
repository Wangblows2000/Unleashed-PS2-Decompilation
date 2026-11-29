#include "common.h"
struct S4C7B50 { char pad[0x1A8]; s32 inv; void* p; };
extern "C" int func_001F8160(void*);
extern "C" int func_004C7B50(S4C7B50* s) {
    if (!s->p) return 1;
    int r = func_001F8160(s->p);
    if (s->inv) r = !(bool)r;
    return r;
}
