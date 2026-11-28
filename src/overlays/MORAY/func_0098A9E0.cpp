#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086CAC8 {
    f32 x; f32 y; f32 z;
    C_0086CAC8(const char* s) { func_001F9760(this, s); }
    virtual ~C_0086CAC8() {}
};
struct O { u8 unk0[0x9E0]; f32 unk9E0; u8 p1[4]; f32 unk9E8; u8 p2[0xCA0 - 0x9EC]; f32 unkCA0; u8 p3[4]; f32 unkCA8; };
extern u8 D_007C2DD0[];
extern "C" f32 func_001F93A0(C_0086CAC8*);
extern "C" u8 func_0098A9E0(O* s) {
    C_0086CAC8 t((const char*)D_007C2DD0);
    t.x = s->unkCA0 - s->unk9E0;
    t.z = s->unkCA8 - s->unk9E8;
    return !(func_001F93A0(&t) < 0.0f);
}
