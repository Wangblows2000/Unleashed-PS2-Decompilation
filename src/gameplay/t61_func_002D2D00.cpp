#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
struct NR {};
struct Opt {
    bool has;
    s32 v;
    bool is_init() const { return has; }
    void assign_value(const s32& x, NR) { v = x; }
    void destroy_impl(NR) { has = false; }
    void destroy() { if (has) destroy_impl(NR()); }
    void* address() { return &v; }
    void construct(s32 x) { new (address()) s32(x); has = true; }
    void assign(const Opt& o) {
        if (is_init()) {
            if (o.is_init()) assign_value(o.v, NR());
            else destroy();
        } else {
            if (o.is_init()) construct(o.v);
        }
    }
};
struct T {
    s64 a, b;
    s8 c;
    s16 d;
    s8 e, f;
    Opt o;
};
extern "C" T* func_002D2D00(T* t, const T* s) {
    t->a = s->a;
    t->b = s->b;
    t->c = s->c;
    t->d = s->d;
    t->e = s->e;
    t->f = s->f;
    t->o.assign(s->o);
    return t;
}
