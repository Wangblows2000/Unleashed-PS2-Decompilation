#include "common.h"
class RC118A50 { public: virtual void v0(); virtual void v1(); s32 rc; };
union U118A50 { f32 f; RC118A50* o; };
struct E118A50 {
    u32 flags;
    U118A50 u;
    E118A50() { flags = 0x1000001; u.o = 0; }
    E118A50(const E118A50& e) : flags(e.flags), u(e.u) {
        if (flags & 0x8000000) u.o->rc++;
    }
    ~E118A50() {
        if (flags & 0x8000000) {
            if (--u.o->rc == 0) u.o->v1();
        }
    }
};
inline void* operator new(unsigned int, void* p) { return p; }
struct V118A50 { E118A50* data; u32 size; u32 cap; };
extern "C" E118A50* func_0013EAE0(E118A50* p, u32 a, u32 b);
inline void resize(V118A50* t, u32 n, const E118A50& d) {
    if (t->cap < n) {
        u32 nc = n ? n : 4;
        t->data = func_0013EAE0(t->data, t->cap << 3, nc << 3);
        t->cap = nc;
    }
    if (t->size < n) {
        while (t->size < n) {
            E118A50* s = t->data + t->size;
            new (s) E118A50(d);
            t->size++;
        }
    } else {
        for (u32 i = n; i < t->size; i++) {
            E118A50* s = t->data + i;
            s->~E118A50();
        }
        t->size = n;
    }
}
extern "C" void func_00118A50(V118A50* t, V118A50* o) {
    resize(t, o->size, E118A50());
    for (u32 i = 0; i < o->size; i++) {
        E118A50* s = t->data + i;
        new (s) E118A50(o->data[i]);
    }
    t->size = o->size;
}
