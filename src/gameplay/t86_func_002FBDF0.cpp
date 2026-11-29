#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned n);
void func_0067D008(int a, void* b);
void func_0067B560();
struct Q { char pad[0xC]; int f; };
extern Q* D_0077F760[];
extern char D_007D1F10[];
extern char D_007D1F50[];
}
inline void* operator new(unsigned, void* p) { return p; }
struct SP { int a; long* rc; SP(const SP& o) : a(o.a), rc(o.rc) { if (rc) ++*rc; } };
struct Vec { u32 cap; u32 size; SP* data; };
struct Tag {};
static inline void copy_init(Vec* v, SP* first, SP* last, Tag) {
    SP* d = v->data;
    for (; first != last; ++d, ++first) {
        new (d) SP(*first);
        v->size++;
    }
}
extern "C" void func_002FBDF0(Vec* v, SP* first, SP* last) {
    int n = last - first;
    if (v->size > 0x1FFFFFFFu) { func_0067D008(D_0077F760[0]->f, D_007D1F10); func_0067B560(); }
    if (n != 0) {
        SP*& r = v->data;
        SP* p = (SP*)func_000D6BD0(n * 8);
        if (!p) { func_0067D008(D_0077F760[0]->f, D_007D1F50); func_0067B560(); }
        r = p;
        v->cap = n;
        copy_init(v, first, last, Tag());
    }
}
