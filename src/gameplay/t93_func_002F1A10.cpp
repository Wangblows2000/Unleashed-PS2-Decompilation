#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_0067ECC8(void* p, int v, int n);
struct Buf { void* p; int n; inline void clear() { if (p) { func_000D6700(p); p = 0; } n = 0; } };
struct S {
    char pad0[0xC];
    int unkC;
    Buf b[8];
    void* a[43];
    int c[43];
    char pad1[8];
    char m[0x80];
};
extern "C" void func_002F1A10(S* s) {
    s->unkC = 0;
    s->b[0].clear(); s->b[1].clear(); s->b[2].clear(); s->b[3].clear();
    s->b[4].clear(); s->b[5].clear(); s->b[6].clear(); s->b[7].clear();
    for (int i = 0; i < 43; i++) {
        if (s->a[i]) { func_000D6700(s->a[i]); s->a[i] = 0; }
        s->c[i] = 0;
    }
    func_0067ECC8(s->m, 0, 0x80);
}
