#include "common.h"
struct O { u8 unk0[0xA08]; s32 unkA08; u8 pad[0xA50 - 0xA0C]; s32 unkA50; u8 pad2[0xCF0 - 0xA54]; s32 unkCF0; u8 pad3[0xCFC - 0xCF4]; s32 unkCFC; };
extern "C" s32 func_009843D0(O*);
extern "C" void func_0098C700(O* s) {
    if (func_009843D0(s) == 1) {
        if (s->unkA08 != 1) { s->unkCFC = 1; s->unkA08 = 1; }
    } else {
        s->unkA08 = 0;
        if (s->unkA50 != 2 || s->unkCF0 != 1) s->unkCFC = 1;
    }
}
