#include "common.h"
struct R { s32 a; s32 b; s32 c; u8 p[4]; u8 d; };
struct U { u8 p0[0x10]; R* unk10; };
struct V { u8 p0[0xBD4]; f32 unkBD4; };
struct T { u8 p0[0xE74]; V* unkE74; };
extern "C" s32 func_00997AF0(T* s, U* u) {
    u->unk10->a = 1;
    u->unk10->b = 1;
    u->unk10->c = (s32)s->unkE74->unkBD4;
    u->unk10->d = 0;
    return 1;
}
