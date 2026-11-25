#include "common.h"
struct U { u8 p0[0x7C]; f32 unk7C; f32 unk80; f32 unk84; };
struct T { u8 p0[0x998]; U* unk998; };
extern "C" void func_00987770(T* s, f32 a, f32 b) {
    U* u = s->unk998;
    u->unk7C = a;
    u->unk80 = a;
    u->unk84 = b;
}
