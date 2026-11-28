#include "common.h"
struct C_0086BA78 {
    f32 x; f32 y; f32 z;
    C_0086BA78(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_0086BA78() {}
};
struct V4 { f32 x; f32 y; f32 z; f32 w; };
struct O { u8 unk0[0xCD0]; f32 unkCD0; u8 pad[0xCE0 - 0xCD4]; V4 unkCE0; };
extern "C" V4 func_001F8AC0(const C_0086BA78&, s32);
extern "C" void func_00987C10(O* s) {
    s->unkCD0 = 0.0f;
    s->unkCE0 = func_001F8AC0(C_0086BA78(0.0f, 0.0f, 1.0f), (s32)(182.0444336f * s->unkCD0));
}
