// near miss: 7/12, a0 copied to a2, beqz instead of beql+ld ra
#include "common.h"
extern "C" void func_0025B3C0(void* a, void* b);
struct S { char pad[0xC]; void* c; void* d; };
struct F { char pad[8]; u32 flags; };
extern "C" void func_0025C0F0(S* s, F* f) {
    if (f->flags & 0x20) {
        func_0025B3C0(s->c, s->d);
    }
}
