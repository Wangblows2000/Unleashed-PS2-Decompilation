#include "common.h"
extern "C" void func_000E55C0(void* p, int f);
extern "C" int D_008709C0;
struct Inner { int pad; unsigned n:28; int k:4; };
struct Mid { int pad; unsigned n:28; int k:4; };
struct Obj {
    int a;
    Mid* m;
    char* arr;
    int c;
    int n;
    int k;
};
extern "C" int func_000DE040(Obj* self, char* src, int c) {
    self->m = (Mid*)src;
    if (*(int*)src != D_008709C0) {
        self->m = 0;
        return 0;
    }
    self->a = (int)src;
    self->arr = src + 8;
    self->n = self->m->n;
    self->k = *(int*)((char*)self->m + 4) >> 28;
    char* p = self->arr;
    int i = 0;
    goto test;
body:
    func_000E55C0(p + 8, 1);
    i++;
    p += 0x28;
test:
    if (i < self->n) goto body;
    self->c = c;
    return 1;
}
