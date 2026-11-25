#include "common.h"
struct P { u8 p0[0x30]; f32 unk30; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; };
extern "C" void func_0067ECC8(void* d, s32 c, u32 n);
extern "C" void func_00265B20(P* p, u32 size, u32 flags, void* owner);
struct CC_00983F50 { u8 b[0x1070]; CC_00983F50(P* p); };
extern "C" CC_00983F50* func_00984AB0(void* s) {
    P p;
    func_0067ECC8(&p, 0, sizeof(P));
    func_00265B20(&p, sizeof(P), 0x30000006, s);
    p.unk30 = 1.0f;
    p.unk34 = 1.0f;
    p.unk38 = 1.0f;
    p.unk3C = 1.0f;
    p.unk40 = 1.0f;
    return new CC_00983F50(&p);
}
