#include "common.h"
struct Ent { s32 a; s32 b; s32 c; s32 d; };
struct O { u8 unk0[0x5A0]; Ent unk5A0[3]; u8 pad[0x670 - 0x5D0]; s32 unk670; s32 unk674; u8 unk678[0x18]; u8 unk690[0x10]; };
extern "C" void func_0099AA40(O*, void*, s32, s32);
extern "C" void func_0023B100(O*, s32, s32, s32);
extern "C" void func_0023B0A0(O*, s32);
extern "C" void func_0099A200(O* s) {
    s->unk670 = 0;
    s->unk674 = 0;
    func_0099AA40(s, s->unk678, 2, 0);
    func_0099AA40(s, s->unk690, 2, 0);
    for (u32 i = 0; i < 3; i++) {
        func_0023B100(s, 0, s->unk5A0[i].b, 0);
        s->unk5A0[i].a = -1;
    }
    func_0023B0A0(s, 0);
}
