#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    virtual ~C_008621F8() {}
};
struct O_00921910 {
    u8 pad0[0x1648];
    s32 i1648;
    u8 pad164C[0x1654 - 0x164C];
    s32 i1654;
    u8 pad1658[0x1660 - 0x1658];
    C_008621F8 v1660;
    C_008621F8 v1670;
    u8 pad1680[0x1690 - 0x1680];
    C_008621F8 v1690;
    C_008621F8 v16A0;
    C_008621F8 v16B0;
    C_008621F8 v16C0;
    C_008621F8 v16D0;
    s32 i16E0;
    s32 i16E4;
    s32 i16E8;
    f32 f16EC;
    f32 f16F0;
};
extern "C" void func_00921550(O_00921910* self);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" void func_00921910(O_00921910* self, const C_008621F8& a, const C_008621F8& b, s32 c, s32 d, f32 e, f32 f) {
    if (self->i1648) {
        if (self->i1654 == -1) func_00921550(self);
        func_008CF260(&self->v16B0, self->v1660);
        func_008CF260(&self->v16C0, self->v1670);
        func_008CF260(&self->v16D0, self->v16C0);
        func_008CF260(&self->v1690, a);
        func_008CF260(&self->v16A0, b);
        self->i16E0 = c;
        self->i16E4 = d;
        self->f16F0 = f;
        self->i16E8 = 0;
        self->f16EC = e;
    }
}
