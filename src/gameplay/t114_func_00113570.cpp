#include "common.h"
struct X { char pad[0x14C]; f32 f14C; char pad150[4]; f32 f154; };
struct S {
    char pad0[0x28];
    u8 b28;
    char pad29;
    u8 b2A;
    u8 b2B;
    char pad2c[2];
    u8 b2E;
    u8 b2F;
    char pad30[0x10];
    s32 w40;
    char pad44[0xF8 - 0x44];
    char mF8[0x150 - 0xF8];
    f32 f150;
    char pad154[4];
    f32 f158;
    char pad15c[4];
    f32 f160;
    char pad164[4];
    f32 f168;
    char pad16c[0x194 - 0x16C];
    s32 w194;
    bool valid() { return w40 >= 0; }
};
extern X*** D_00872D68;
extern char D_00872DB8;
extern u8 D_00872DB9;
extern u8 D_00872DBA;
extern u8 D_00872DBB;
extern "C" {
s32 func_001139B0(S*);
void func_001142C0(void*);
void func_000F6280(X*);
void func_000F6260(X*);
void func_00527C90(s32);
s32 func_00522DE0();
void func_00522DD0(s32);
void func_001133B0();
void func_000D9530(void*);
void func_00113A20(S*, s32, s32);
}
extern "C" void func_00113570(S* self) {
    if (self->w194 == 0) return;
    if (self->b28 == 0) return;
    if (self->b2E == 1 && self->valid() == 1) return;
    if (func_001139B0(self)) {
        self->b28 = 0;
        return;
    }
    func_001142C0(&D_00872DB8);
    X** pp = *D_00872D68;
    X* x = pp ? *pp : 0;
    s32 st = D_00872DBB;
    if (self->b2B == 1) {
        if (x) {
            func_000F6280(x);
            func_00527C90(0);
            D_00872DBB = 0;
        }
    } else if (st == 1 && x) {
        func_000F6260(x);
    }
    if (self->b2A == 1) {
        self->f150 = x->f14C;
        self->f158 = x->f154;
        self->f160 = self->f150;
        self->f168 = self->f158;
    }
    s32 f = self->b2F == 1;
    if (f) D_00872DBA = 1;
    s32 vv = self->valid();
    if (vv) {
        D_00872DBA = 0;
        D_00872DB9 = 1;
    }
    s32 old = func_00522DE0();
    if (D_00872DB9 == 1) func_00522DD0((s32)func_001133B0);
    func_000D9530(self->mF8);
    if (self->valid() == 1) func_00113A20(self, 0x307, 0);
    else func_00113A20(self, 0x305, 0x60);
    func_00522DD0(old);
    if (self->b2B == 1 && x) {
        D_00872DBB = st;
        if (st) {
            func_000F6260(x);
            func_00527C90(1);
        } else {
            func_000F6280(x);
            func_00527C90(0);
        }
    }
}
