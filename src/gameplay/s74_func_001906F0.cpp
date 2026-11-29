#include "common.h"
struct E16 { int a, b, c; u8 d; };
struct H { int n; int* data; };
struct S { char pad[0x6CC]; int* p6CC; E16* p6D0; H* p6D4; };
extern "C" void func_00190830(void*);
extern "C" void* func_000D6550(int, int, int, int);
extern "C" void func_001906F0(S* self) {
    func_00190830(self);
    self->p6CC = (int*)func_000D6550(0xD8, 0, 0, 0);
    int i = 0;
    do { self->p6CC[i] = -1; i++; } while (i < 0x36);
    self->p6D0 = (E16*)func_000D6550(0x60, 0, 0, 0);
    i = 0;
    do {
        E16* e = &self->p6D0[i];
        e->a = -1; e->b = 10; e->c = -1; e->d = 0;
        i++;
    } while (i < 6);
    self->p6D4 = (H*)func_000D6550(8, 0, 0, 0);
    self->p6D4->n = 10;
    self->p6D4->data = (int*)func_000D6550(self->p6D4->n * 12, 0, 0, 0);
    i = 0;
    goto test;
body:
    {
        int* e = self->p6D4->data + i * 3;
        e[0] = -1; e[1] = 0; e[2] = 0;
        i++;
    }
test:
    if (i < self->p6D4->n) goto body;
}
