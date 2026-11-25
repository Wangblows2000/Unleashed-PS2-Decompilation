#include "common.h"
struct P { u8 p0[0x30]; f32 unk30; f32 unk34; u8 p1[8]; s32 unk40; };
extern "C" void func_00265B20(P* p, u32 size, u32 flags, void* owner);
struct CC_00984C90 { u8 b[0xF30]; CC_00984C90(P* p); };
extern "C" CC_00984C90* func_00986170(void* s) {
    P p;
    func_00265B20(&p, sizeof(P), 0x30000001, s);
    p.unk30 = 5.0f;
    p.unk34 = 7.0f;
    p.unk40 = -1;
    return new CC_00984C90(&p);
}
