#include "common.h"
struct S161750 { char pad[0x20]; char o20[0x120 - 0x20]; s32 w120; char pad124[0x140 - 0x124]; char o140[0x10]; char o150[0x14]; char o164[4]; s32 w168; char pad16C[0x190 - 0x16C]; char o190[0xC]; f32 f19C; char pad1A0[0x1BC - 0x1A0]; f32 f1BC; f32 f1C0; u8 b1C4; };
extern "C" s32 func_0039C900(S161750*);
extern "C" s32 func_00441000(void*, s32);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" s32 func_00160AF0(void*, s32);
extern "C" void func_00161880(S161750*, void*, s32, s32, s32, f32);
extern "C" void CNNExtractMotion_vfunc04(void*);
static inline bool ok(S161750* s, s32 a) {
    if (!func_0039C900(s)) return false;
    if (!func_00441000(s->o140, a)) return false;
    return true;
}
extern "C" s32 func_00161750(S161750* s, s32 a, s32 b, f32 f) {
    if (!ok(s, a)) return 0;
    if (s->w168 && f > 0.0f) {
        func_0067EB10(s->o190, s->o164, 0x2C);
        s->b1C4 = 1;
        s->f1BC = f;
        s->f1C0 = f;
        func_00161880(s, s->o164, a, b, func_00160AF0(s->o150, a), s->f19C);
    } else {
        s->b1C4 = 0;
        func_00161880(s, s->o164, a, b, func_00160AF0(s->o150, a), -1.0f);
    }
    CNNExtractMotion_vfunc04(s->o20);
    s->w120 = a;
    return 1;
}
