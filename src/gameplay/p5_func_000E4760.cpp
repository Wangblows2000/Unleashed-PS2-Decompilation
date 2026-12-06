#include "common.h"
#pragma inline_depth(6)
struct N0E4760 {
    char pad0[4];
    u16 flags;
    char pad6[6];
    N0E4760* next;
    char pad10[4];
    N0E4760* child;
};
extern "C" inline void func_000E4880(N0E4760* self) {
    self->flags |= 1;
}
extern "C" inline void func_000E4760(N0E4760* n) {
    for (N0E4760* c = n->child; c; c = c->next) {
        func_000E4880(c);
        func_000E4760(c);
    }
}
// Taking the address forces an out-of-line copy of the recursive inline function.
void* p5_ref_000E4760 = (void*)&func_000E4760;
