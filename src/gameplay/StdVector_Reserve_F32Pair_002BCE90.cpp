#include "common.h"
extern "C" char* D_0077F760[];
extern "C" char D_007CE2D0[];
extern "C" char D_007CE2F0[];
extern "C" void func_0067D008(void* f, const char* s, ...);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
struct E { f32 a, b; };
template <class T> static inline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
struct Vec {
    u32 cap;
    u32 size;
    E* data;
    Vec() : cap(0), size(0), data(0) {}
    ~Vec() {
        size = 0;
        if (data) func_000D6BF0(data);
    }
    void swap(Vec& o) {
        if (this != &o) {
            Swap(cap, o.cap);
            Swap(data, o.data);
            Swap(size, o.size);
        }
    }
};
extern "C" void StdVector_Reserve_F32Pair(Vec* v, u32 n) {
    if (v->cap < n) {
        if (n > 0x1FFFFFFF) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007CE2D0);
            func_0067B560();
        }
        Vec t;
        E* p = (E*)func_000D6BD0(n << 3);
        if (!p) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007CE2F0);
            func_0067B560();
        }
        t.cap = n;
        t.data = p;
        E* s = v->data;
        E* e = s + v->size;
        for (; s < e; s++, p++) {
            if (p) {
                p->a = s->a;
                p->b = s->b;
            }
            t.size++;
        }
        t.swap(*v);
    }
}
/* StdVector_Reserve_F32Pair was func_002BCE90 (address 0x002BCE90); evidence: analysis/naming/names.csv */
