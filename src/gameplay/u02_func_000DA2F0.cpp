#include "common.h"
extern "C" void func_000D6700(void*);
static inline void reset(void*& t) { if (t) { func_000D6700(t); t = 0; } }
struct S14 { char pad[0x14]; void* p; };
extern "C" void func_000DA2F0(S14* s) {
    if (s->p) {
        reset(s->p);
    }
}
