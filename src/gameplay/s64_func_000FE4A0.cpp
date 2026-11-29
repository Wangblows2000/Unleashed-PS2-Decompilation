#include "common.h"
struct G { char pad[0xC]; int p; };
extern G* D_0077F760[4];
extern char D_007A8E70[]; extern char D_007A8EB0[];
extern "C" {
void func_0067D008(int, const char*);
void func_0067B560();
void* func_000D6BD0(unsigned int);
void func_000F98C0(void*, void*);
}
struct E { char b[12]; };
struct V { int cap; unsigned size; E* data; };
struct Z {};
static inline int dist(E* a, E* b, Z) { return b - a; }
extern "C" void func_000FE4A0(V* v, E* first, E* last) {
    int n = dist(first, last, Z());
    if (v->size > 0x15555555) {
        func_0067D008(D_0077F760[0]->p, D_007A8E70);
        func_0067B560();
    }
    if (n) {
        E** pd = &v->data;
        E* p = (E*)func_000D6BD0(n * 12);
        if (!p) {
            func_0067D008(D_0077F760[0]->p, D_007A8EB0);
            func_0067B560();
        }
        *pd = p;
        v->cap = n;
        E* d = v->data;
        while (first != last) {
            if (d) func_000F98C0(d, first);
            v->size++;
            d++;
            first++;
        }
    }
}
