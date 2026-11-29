#include "common.h"
extern "C" void func_000D6700(void* p);
struct S28FC40 { char pad[0xC]; void* p; s32 n; u8 f; };
extern "C" void func_0028FC40(S28FC40* s) {
    if (s->f) {
        if (s->p) {
            func_000D6700(s->p);
            s->p = 0;
        }
    }
    s->p = 0; s->n = 0; s->f = 0;
}
