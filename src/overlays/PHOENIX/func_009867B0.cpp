#include "common.h"
struct T { u8 p0[0x4B0]; u8 unk4B0[0x594 - 0x4B0]; void* unk594; u8 p1[0x5A0 - 0x598]; u8 unk5A0[0xF80 - 0x5A0]; u8 unkF80[0x10D0 - 0xF80]; void* unk10D0; u8 unk10D4[4]; };
extern "C" void func_009867B0(T* s, s32 flag) {
    if (flag) {
        s->unk594 = s->unk5A0;
        s->unk10D0 = s->unk4B0;
    } else {
        s->unk594 = s->unkF80;
        s->unk10D0 = s->unk10D4;
    }
}
