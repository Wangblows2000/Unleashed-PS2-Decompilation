#include "common.h"
class UnkVirt_002AF350_A { public: char pad[0x30]; virtual void v0(s32, s32); };
class UnkVirt_002AF350_B { public: char pad[0x80]; virtual void v0(s32, s32); };
struct S { s32 f0; char pad[0x2C]; UnkVirt_002AF350_A a; char pad2[0xC]; UnkVirt_002AF350_B b; };
extern "C" const s32 D_008714B0 __attribute__((section(".sdata")));
extern "C" void func_002AF350(S* self, s32 x) {
    if (D_008714B0 != 0) {
        self->a.v0(self->f0, x);
        self->b.v0(self->f0, x);
    }
}
