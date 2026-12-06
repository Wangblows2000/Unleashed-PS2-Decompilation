// near miss: 21/61, original keeps dead blocks (orphan dsll32, b over dead else)
#include "common.h"
extern "C" void func_000D15C0(void* e);
extern "C" void func_002D0BB0(void* out, void* e, void* a, void* b, void* c);
class C_0084A6A0 {
public:
    virtual ~C_0084A6A0() {}
};
class C_00852F40 : public C_0084A6A0 {
public:
    s32 a;
    s32 b;
    C_00852F40(s32 x, s32 y) : a(x), b(y) {}
    virtual ~C_00852F40() {}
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
extern "C" void func_002CEBA0(Obj* self, void* out) {
    s32 b = self->w20;
    s32 a = self->w1C;
    if (!(a < b)) {
        if (!(self->flags & 4)) return;
        C_00852F40 e(a, b);
        func_000D15C0(&e);
    }
    unsigned long i = 0;
    goto test;
body:
    {
        Ent* e = &self->ents[(s32)i];
        if (self->w1C == e->key) {
            func_002D0BB0(out, e, e->data, self->sub38, self->b5C ? self->sub60 : 0);
        }
    }
    i++;
test:
    if (i < self->n) goto body;
}
