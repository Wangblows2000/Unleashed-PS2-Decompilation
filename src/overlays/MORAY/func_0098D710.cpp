#include "common.h"
struct V { u8 unk0[0x94]; f32 unk94; f32 unk98; f32 unk9C; };
struct O { u8 unk0[0xA50]; s32 unkA50; };
extern "C" V* func_002EFB60();
extern "C" f32 func_0098D710(O* s) {
    f32 r = 0.0f;
    switch (s->unkA50) {
    case 0: r = func_002EFB60()->unk94; break;
    case 1: r = func_002EFB60()->unk98; break;
    case 2: r = func_002EFB60()->unk9C; break;
    }
    return r;
}
