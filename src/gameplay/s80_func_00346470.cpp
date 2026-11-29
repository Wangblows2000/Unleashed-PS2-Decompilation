#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00886A60[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void func_000E1670(void* a);
extern "C" void func_000E16E0(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
struct R { char pad[8]; u32 flags; };
extern "C" R* func_000E1830(void* a, int b);
extern "C" void func_003462C0(void* a, int b, int c, int d);
struct Obj { char pad[0xC4]; u8 mode; };
extern "C" void func_00346470(Obj* self) {
    void* p;
    void* t;
    R* r;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00886A60);
            D_00872C34 = 1;
        }
        t = D_00874C40;
        D_00872CC0 = t;
    }
    p = D_00872CC0;
    r = func_000E1830(p, 0);
    if (self->mode == 1) {
        if (r->flags & 0x20) func_003462C0(self, -1, 1, -1);
    }
}
