#include "common.h"
struct Big { u32 d[8]; };
struct Node { u32 d[4]; };
struct Pad { char p[8]; u32 f8; };
struct Self { char p[0x920]; s32 n; };
extern Big D_00874C40;
extern Node D_008914A0;
extern Big* D_00872CC0;
extern s8 D_00872C34;
extern "C" {
void func_000E1670(Big*);
void func_000E16E0();
void func_00539F80(Big* m, void (*d)(), Node* b);
Pad* func_000E19A0(Big*);
void func_00445F00(Self*);
void func_003E30C0(Self*);
}
static inline Big* i1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_003E3380(Self* self) {
    Pad* p = func_000E19A0(i1());
    if (p->f8 & 0x80) {
        func_00445F00(self);
        self->n++;
        if (self->n > 1) self->n = 0;
    }
    if (p->f8 & 0x40) {
        func_00445F00(self);
        self->n--;
        if (self->n < 0) self->n = 1;
    }
    func_003E30C0(self);
}
