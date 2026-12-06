// near miss: 12/37, size reloads: original reloads size 3x, C CSEs them
#include "common.h"
extern "C" void func_000D6BF0(void*);

struct E_0017D0B0 {
    s32 a;
    s32 b;
    s32 c;
    void* p;
    E_0017D0B0() : b(0), c(0), p(0) {}
    ~E_0017D0B0() {
        if (p) {
            func_000D6BF0(p);
        }
    }
};

struct V_0017D0B0 {
    s32 pad;
    u32 size;
    E_0017D0B0* data;
    u32 sz() const { return size; }
    u32 sn() { return size; }
    E_0017D0B0* begin() { return data; }
    E_0017D0B0* end() { return data + size; }
};

extern "C" void func_0017D370(V_0017D0B0*, E_0017D0B0*, u32, E_0017D0B0*);
extern "C" void func_0017D230(V_0017D0B0*, E_0017D0B0*, E_0017D0B0*);

extern "C" void func_0017D0B0(V_0017D0B0* v, u32 n) {
    if (v->sz() < n) {
        func_0017D370(v, v->end(), n - v->size, &E_0017D0B0());
    } else if (n < v->sz()) {
        func_0017D230(v, v->begin() + n, v->end());
    }
}
