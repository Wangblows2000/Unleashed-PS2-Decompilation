#include "common.h"
extern "C" s32 func_000FD610(void*);
extern "C" s32 func_000FD720(void*);
extern "C" void func_000D9530(void*);
extern "C" s32 func_0051EE30(s32, s32);
extern "C" void func_00525660(s32);
extern "C" void func_00525710(s32, s32, s32, s32);
extern "C" void func_00528130(s32);
extern "C" void func_00527EB0(s32);
extern "C" s32 func_000DA3B0(void*);
extern "C" void func_005256E0(s32, s32);
extern "C" void func_00525760(s32, s32);
extern "C" void func_00456A60(void*, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00525A30(s32, void*, s32, f32);
extern "C" void func_00525EC0();
extern "C" f32 D_0087228C;
extern "C" f32 D_00872290;
extern "C" f32 D_00872288;
struct T45A700 {
    char pad0[4];
    u8 b0 : 1; u8 b1 : 1; u8 b2 : 1;
    char pad5[0x4C - 5];
    u32 u4C;
    u32 u50;
    char pad54[0x5C - 0x54];
    f32 f5C;
    char pad60[0x64 - 0x60];
    s32 s64;
    char pad68[0x98 - 0x68];
    char o98[0xB0 - 0x98];
    char oB0[0x108 - 0xB0];
    char* p108;
};
static inline bool ready1(T45A700* s) {
    if (func_000FD610(s->p108 + 0xB0) && func_000FD720(s->p108 + 0xB0)) return true;
    return false;
}
static inline bool ready2(T45A700* s) {
    if (!ready1(s)) return false;
    func_000D9530(s->o98);
    if (func_0051EE30(0, 0) < 0) return false;
    return true;
}
extern "C" void func_0045A700(T45A700* s) {
    if (ready2(s) && s->b2 && s->u4C < 3 && s->s64 != 2) {
        func_00525660(1);
        func_00525710(0, 0, 0, 0);
        func_00528130(1);
        func_00527EB0(0);
        func_005256E0(func_000DA3B0(s->o98), 1);
        func_00525760(2, 1);
        f32 w = 256.0f + D_0087228C * (f32)s->u50;
        func_00456A60(s->oB0, -1, 320.0f - w / 2.0f, D_00872290, w * s->f5C, D_00872288, 0.0f, 0.0f, s->f5C, 1.0f);
        func_00525A30(1, s->oB0, 4, -1.0f);
        func_00525EC0();
        func_00528130(2);
        func_00527EB0(1);
    }
}
