// near miss: 21/61, dead-code blocks after throw and ternary, index addu order
#include "common.h"
extern "C" u8 D_00852F40[];
extern "C" u8 D_0084A6A0[];
extern "C" void func_000D15C0(void* e);
extern "C" void func_003106B0(void* out, void* e, void* a, void* b, void* c);
struct Exc {
    void* vt;
    s32 a;
    s32 b;
};
struct Ent {
    s32 key;
    char data[0x4C];
};
struct Obj {
    char pad0[4];
    u32 n;
    Ent* ents;
    char padC[0x1C - 0xC];
    s32 w1C;
    s32 w20;
    char pad24[0x34 - 0x24];
    u8 flags;
    char pad35[3];
    char sub38[0x5C - 0x38];
    u8 b5C;
    char pad5D[3];
    char sub60[4];
};
extern "C" void func_003105B0(Obj* self, void* out) {
    s32 b = self->w20;
    s32 a = self->w1C;
    if (!(a < b)) {
        if (!(self->flags & 4)) return;
        Exc e;
        e.vt = D_00852F40;
        e.a = a;
        e.b = b;
        func_000D15C0(&e);
        e.vt = D_0084A6A0;
    }
    for (unsigned long i = 0; i < self->n; i++) {
        Ent* e = &self->ents[(s32)i];
        if (self->w1C == e->key) {
            func_003106B0(out, e, e->data, self->sub38, self->b5C ? self->sub60 : 0);
        }
    }
}
