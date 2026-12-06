#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x; f32 y; f32 z;
    CVector_MORAY(const char* s) { func_001F9760(this, s); }
    virtual ~CVector_MORAY() {}
};
struct O { u8 unk0[0x9E0]; f32 unk9E0; u8 p1[4]; f32 unk9E8; u8 p2[0xCA0 - 0x9EC]; f32 unkCA0; u8 p3[4]; f32 unkCA8; };
extern u8 D_007C2DD0[];
extern "C" f32 func_001F93A0(CVector_MORAY*);
extern "C" u8 func_0098A9E0(O* s) {
    CVector_MORAY t((const char*)D_007C2DD0);
    t.x = s->unkCA0 - s->unk9E0;
    t.z = s->unkCA8 - s->unk9E8;
    return !(func_001F93A0(&t) < 0.0f);
}
