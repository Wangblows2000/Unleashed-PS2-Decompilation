#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_008621F8() {}
};
struct O_00916E40 {
    u8 pad0[0x520];
    C_008621F8 v520;
    u8 pad530[0x994 - 0x530];
    s32 state;
    u8 pad998[0xBB8 - 0x998];
    f32 fBB8;
};
struct A_00916E40 { u8 pad0[0x10]; C_008621F8* p10; };
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" C_008621F8 func_00912E50(O_00916E40* self);
extern "C" f32 func_001F94F0(const C_008621F8& a, const C_008621F8& b);
extern "C" s32 func_00916E40(O_00916E40* self, A_00916E40* arg) {
    if (self->state == 4) return 0;
    C_008621F8 t = func_008D0870(self->v520, C_008621F8(0.0f, 2.0f, 0.0f));
    func_008CF260(arg->p10, t);
    if (func_001F94F0(t, func_00912E50(self)) >= self->fBB8) return 0;
    return 1;
}
