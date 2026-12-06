#include "common.h"
struct S { u8 pad[8]; u32 n8; u8 pad2[4]; u32 lim; };
extern "C" f32 func_002B8200(S* s);
extern "C" f32 func_002B8070(S* s) {
    f32 r = func_002B8200(s);
    u32 n = s->n8 + 4;
    s->n8 = n;
    u32 lim = s->lim;
    if (lim < n) {
        s->n8 = lim;
    }
    return r;
}
