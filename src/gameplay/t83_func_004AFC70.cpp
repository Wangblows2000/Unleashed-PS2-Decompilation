#include "common.h"
extern "C" void* func_0047D8A0(void);
extern "C" s8 func_0047DAA0(void* p);
struct S4AFC70 {
    char pad0[0x60C];
    u8 b60C;
    char pad60D[0x628 - 0x60D];
    f32 f628, f62C, f630, f634, f638, f63C;
    char pad640[4];
    f32 f644, f648, f64C, f650;
    char pad654[0x688 - 0x654];
    s16 h688;
};
extern "C" void func_004AFC70(S4AFC70* s) {
    bool b;
    if (s->b60C) {
        b = s->h688 == 0;
    } else {
        b = func_0047DAA0(func_0047D8A0()) == 0;
        func_0047DAA0(func_0047D8A0());
    }
    if (b) {
        s->f628 = -6.5f;
        s->f62C = 25.0f;
        s->f630 = -6.5f;
    } else {
        s->f628 = -5.5f;
        s->f62C = 22.0f;
        s->f630 = -5.5f;
    }
    if (b) {
        s->f634 = -5.5f;
        s->f638 = -5.5f;
        s->f63C = 36.0f;
    } else {
        s->f634 = -5.5f;
        s->f638 = -5.8f;
        s->f63C = 24.0f;
    }
    if (b) {
        s->f644 = -5.5f;
        s->f648 = -5.5f;
        s->f64C = -5.5f;
        s->f650 = 30.0f;
    } else {
        s->f644 = -6.0f;
        s->f648 = -6.5f;
        s->f64C = -5.5f;
        s->f650 = 28.0f;
    }
}
