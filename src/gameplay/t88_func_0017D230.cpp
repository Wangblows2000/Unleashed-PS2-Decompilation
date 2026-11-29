#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Z { char pad[8]; void* p; };
struct E { f32 f; Z b; };
struct V { s32 x0; s32 size; E* data; };
extern "C" void func_0017D800(Z* d, Z* s);
inline void d3(Z* z) { if (z) { if (z->p) func_000D6BF0(z->p); } }
inline void d2(Z* z) { if (z) d3(z); }
inline void d1(Z* z) { if (z) d2(z); }
inline void d0(E* e) { if (e) d1(&e->b); }
extern "C" E* func_0017D230(V* v, E* first, E* last) {
    if (first == last) return first;
    E* end = v->data + v->size;
    s32 n = end - last;
    if (n != 0) {
        E* s;
        E* d;
        d = first;
        s = last;
        for (; s < end; ++s, ++d) {
            d->f = s->f;
            func_0017D800(&d->b, &s->b);
        }
    }
    for (E* p = first + n; p < end; ++p) d0(p);
    v->size -= last - first;
    return first;
}
