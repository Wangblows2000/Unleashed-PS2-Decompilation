#include "common.h"
struct P { u8 p0[0x30]; f32 unk30; f32 unk34; u8 p1[8]; };
extern "C" void func_00265B20(P* p, u32 size, u32 flags, void* owner);
struct CC_00983F80 { u8 b[0x5BA0]; CC_00983F80(P* p); };
extern "C" CC_00983F80* func_00987DB0(void* s) {
    P p;
    func_00265B20(&p, sizeof(P), 0x30000008, s);
    p.unk30 = 5.0f;
    p.unk34 = 7.0f;
    return new CC_00983F80(&p);
}
