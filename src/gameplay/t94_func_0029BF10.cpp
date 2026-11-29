#include "common.h"
extern "C" char D_007CC7A0[];
extern "C" int func_00681DD8(void* a, void* b, int n);
extern "C" void* func_000D6550(int n, int a, int b, int c);
struct E29 { int* p; u32 bits; };
struct H29 { int a; int b; int c; int d; int e; int f; };
struct S29 { void* d; int f4; int f8; int n; int f10; int* f14; E29* e; };
extern "C" int func_0029BF10(S29* s, char* d, int unused, int shift) {
    int ok = 0;
    if (func_00681DD8(d, D_007CC7A0, 4) == 0) ok = 1;
    if (!ok) return 0;
    s->d = d;
    s->f4 = *(int*)(d + 0x8);
    s->f8 = *(int*)(d + 0x10);
    s->n = *(int*)(d + 0x14);
    s->f10 = *(int*)(d + 0xC);
    if (s->n > 0) {
        s->e = (E29*)func_000D6550(s->n * 8, 0, 0, 0);
        int* p = (int*)(d + 0x20);
        for (int i = 0; i < s->n; i++) {
            s->e[i].p = p;
            s->e[i].bits = 0;
            for (int j = 0; j < p[0]; j++) {
                s->e[i].bits |= 1 << ((p + 1)[j] + shift);
            }
            p += p[0] + 1;
        }
    }
    s->f14 = (int*)d + *(int*)(d + 0x18) / 4;
    return 1;
}
