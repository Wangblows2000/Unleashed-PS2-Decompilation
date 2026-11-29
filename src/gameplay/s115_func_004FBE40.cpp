#include "common.h"
struct SBE40 { char pad[8]; s32 f8; s32 fC; char pad2[8]; u32 f18; };
extern "C" void func_004FC220(SBE40*, s32);
extern "C" void func_004FBE40(SBE40* s, s32 a) {
    s->f8 = a;
    if (a == 0xC) {
        if (s->f18 & 0xF00000) s->f8 = 9;
        else if (s->f18 & 0xF00F) s->f8 = 8;
        else if (s->f18 & 0xF0000) s->f8 = 10;
        else s->f8 = 7;
    }
    if (s->f18 & 0xF00000) s->fC = 4;
    else if (s->f18 & 0xF00F) s->fC = 3;
    else if (s->f18 & 0xF0000) s->fC = 5;
    else s->fC = 2;
    func_004FC220(s, 5);
}
