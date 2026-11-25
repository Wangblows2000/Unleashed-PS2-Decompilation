#include "common.h"
struct T { u8 p0[0xA08]; s32 unkA08; u8 p1[0xA50 - 0xA0C]; u32 unkA50; u8 p2[0xA84 - 0xA54]; f32 unkA84; u8 p3[0xBE8 - 0xA88]; s32 unkBE8; };
extern "C" f32 func_0098C880(T* s);
extern "C" void func_00988570(T* s) {
    if (s->unkA08 == 1 || s->unkA50 >= 2) {
        if (s->unkA84 >= func_0098C880(s)) s->unkBE8 = 1;
    } else {
        s->unkA84 = 0.0f;
    }
}
