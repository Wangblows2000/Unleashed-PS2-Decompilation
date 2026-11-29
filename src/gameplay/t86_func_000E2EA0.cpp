#include "common.h"
struct E0E2EA0 { s32 type; char pad4[8]; u32 mask; char pad10[9]; u8 b19; char pad1A[2]; };
struct T0E2EA0 { char pad[8]; E0E2EA0* e; };
class UnkVirt_000E2EA0 { public: char pad[0x114];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(UnkVirt_000E2EA0*, E0E2EA0*, s32); virtual void v7(UnkVirt_000E2EA0*, E0E2EA0*); };
extern "C" u32 func_000E15F0(u32*, u8);
extern "C" void func_000E2EA0(UnkVirt_000E2EA0* self, T0E2EA0* t, u32* flags, s32 idx) {
    E0E2EA0* e = &t->e[idx];
    switch (e->type) {
    case 0x20:
        if ((*flags & e->mask) && func_000E15F0(flags, e->b19) >= 20) self->v6(self, e, 7);
        else self->v7(self, e);
        break;
    case 0x40:
        if ((*flags & e->mask) && func_000E15F0(flags, e->b19) < 20) self->v6(self, e, 7);
        else self->v7(self, e);
        break;
    }
}
