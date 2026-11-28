#include "common.h"
struct C_0086CAC8 {
    f32 x; f32 y; f32 z;
    C_0086CAC8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_0086CAC8() {}
};
struct V4 { f32 x; f32 y; f32 z; f32 w; };
struct O { u8 unk0[0x530]; V4 unk530; };
extern "C" V4 func_001F8BE0(const C_0086CAC8&, s32);
extern "C" void func_00999480(O* s, s32 a) {
    s->unk530 = func_001F8BE0(C_0086CAC8(0.0f, -1.0f, 0.0f), a);
}
