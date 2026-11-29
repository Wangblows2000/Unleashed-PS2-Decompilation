#include "common.h"
struct Q { int f0; int f4; s16 f8; s16 fA; int fC; int f10; };
struct E { char pad[0x1A]; s16 f1A; u16 f1C; u16 f1E; };
struct R { char pad[0x14]; int f14; };
struct A { char pad[4]; char* f4; };
struct T { char pad[0xC]; A* fC; };
extern "C" int func_000FE040(void* x, int k);
extern "C" void func_00681AF0(int k);
extern "C" int func_00681DD8(int k, E* e, int v);
extern "C" R* func_000FDA10(void* x, int h);
extern "C" void func_00504520(int a, char* b, Q* c, int d, int e, int f, int g);
extern "C" int func_000DA7C0(T* self, void* x, Q* q, E* e, int n, int idx) {
    int h = func_000FE040(x, q->f4);
    if (h < 0) return 0;
    Q l = *q;
    if (n > 0) {
        func_00681AF0(q->f4);
        for (int i = 0; i < n; i++, e++) {
            if (func_00681DD8(q->f4, e, e->f1A) == 0) {
                if (e->f1C != 0xFF) l.f8 = e->f1C;
                if (e->f1E != 0xFF) l.fA = e->f1E;
                break;
            }
        }
    }
    func_00504520(func_000FDA10(x, h)->f14, self->fC->f4 + idx * 0x50, &l, 0, 1, 1, 0);
    return 1;
}
