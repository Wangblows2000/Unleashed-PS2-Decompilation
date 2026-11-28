#include "common.h"
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual f32 v1();
    u8 pad[0xA50 - 0x20]; s32 uA50;
};
extern "C" f32 func_0098D2F0(O* s) {
    f32 r = 0.0f;
    switch (s->uA50) {
    case 0: r = 180.0f * s->v1(); break;
    case 1: r = 200.0f * s->v1(); break;
    case 2: r = 220.0f * s->v1(); break;
    }
    return r;
}
