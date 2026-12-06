#include "common.h"
struct S { char pad[0x50]; s32 n; s32* p; };
struct It { s32* p; It(s32* q) : p(q) {} };
extern "C" s32 func_000DFF60(S* s, s32* out, s32 max) {
    It it(s->p);
    s32 n = s->n;
    s32 i = 0;
    while (n > 0) {
        s32 c = i < max;
        if (!c) return i;
        n--; i++;
        *out = *it.p;
        it.p++; out++;
    }
    return i;
}
