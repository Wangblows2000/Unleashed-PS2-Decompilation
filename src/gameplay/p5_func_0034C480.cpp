#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_0034C3D0(void* p);
struct Holder { void* p; };
struct Obj { char pad[8]; Holder m; };
inline void Holder_release(Holder* a) { Holder* g = a; void* q = g->p; func_000D6BF0(q); }
extern "C" void* func_0034C480(Obj* self, s16 flag) {
    if (self) {
        func_0034C3D0(self);
        Holder* h = &self->m;
        if (h->p) Holder_release(&self->m);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
