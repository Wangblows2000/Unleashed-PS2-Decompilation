#include "common.h"
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~C_00866548() {}
};
struct S {
    char pad0[0x9EC]; s32 f9EC;
    char pad1[0xA38 - 0x9F0]; s32 fA38;
    char pad2[0xAA0 - 0xA3C]; C_00866548 vAA0;
};
struct G { char pad[0x1C]; f32 f1C; };
extern "C" G* func_002EE590();
extern "C" G* func_002EE3E0();
extern "C" const C_00866548 D_007A7090;
extern "C" C_00866548 func_008D0250(const C_00866548& a, const C_00866548& b);
extern "C" void func_0095F5D0(S* self, s32 a) {
    self->fA38 = a;
    if (a) {
        f32 h;
        if (self->f9EC) h = func_002EE590()->f1C;
        else h = func_002EE3E0()->f1C;
        func_008D0250(self->vAA0, C_00866548(0.0f, h, 0.0f));
    } else {
        func_008D0250(self->vAA0, D_007A7090);
    }
}
