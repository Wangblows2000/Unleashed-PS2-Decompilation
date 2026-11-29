#include "common.h"
extern "C" u8 D_0077F760[];
extern "C" char D_0099AA20[];
extern "C" char D_0099AC10[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
inline void* operator new(unsigned int, void* p) { return p; }
static inline void fail(const char* m) {
    func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), m);
    func_0067B560();
}
struct T { s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28; };
struct Vec {
    u32 cap; u32 size; T* data;
    Vec() : cap(0), size(0), data(0) {}
    ~Vec() { size = 0; if (data) func_000D6BF0(data); }
    void swap(Vec& o) {
        if (this != &o) {
            u32 c = cap; cap = o.cap; o.cap = c;
            T* d = data; data = o.data; o.data = d;
            u32 s = size; size = o.size; o.size = s;
        }
    }
};
static inline u32 newcap(const Vec* v, u32 need) {
    u32 c = v->cap ? v->cap : 1;
    while (need > c) { if (c < 0x02E8BA2E) c *= 2; else c = 0x05D1745D; }
    return c;
}
static inline void grow(Vec* v, T* pos, u32 n, const T* x, u32 need) {
    Vec b;
    u32 c = newcap(v, need);
    T* p = (T*)func_000D6BD0(c * sizeof(T));
    if (!p) fail(D_0099AC10);
    b.cap = c;
    b.data = p;
    T* s = v->data;
    T* e = s + v->size;
    for (; s < pos; ++s, ++p) { new (p) T(*s); b.size++; }
    for (; n; ++p, --n) { new (p) T(*x); b.size++; }
    for (; s < e; ++s, ++p) { new (p) T(*s); b.size++; }
    b.swap(*v);
}
static inline void fill_n(T* p, u32 n, const T& x) {
    for (; n; --n, ++p) *p = x;
}
extern "C" void func_0098C600(Vec* v, T* pos, u32 n, const T* x) {
    if (n == 0) return;
    if (!(n < 0x05D1745E && v->size <= 0x05D1745D - n)) fail(D_0099AA20);
    u32 need = v->size + n;
    if (need <= v->cap) {
        T* p;
        T* e = v->data + v->size;
        u32 after = e - pos;
        if (after < n) {
            p = e;
            for (; after < n; ++p, --n) { new (p) T(*x); v->size++; }
            for (T* q = pos; q < e; ++q, ++p) { new (p) T(*q); v->size++; }
        } else {
            p = e;
            for (T* q = e - n; q < e; ++q, ++p) { new (p) T(*q); v->size++; }
            s32 k = after - n;
            if (e - k <= x && x < e) x += n;
            T* se = pos + k;
            T* de = e;
            while (pos < se) { --se; --de; *de = *se; }
        }
        fill_n(pos, n, *x);
    } else {
        grow(v, pos, n, x, need);
    }
}
