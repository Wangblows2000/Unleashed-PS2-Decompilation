#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
extern "C" C_008621F8 D_00945DD0[];
extern "C" C_008621F8 D_00945D80[];
struct S9307F0 { u8 p0[0xD0]; s32 uD0; u8 pD4[4]; s32 uD8; };
extern "C" C_008621F8 func_009307F0(S9307F0* s, s32 i) {
    s32 v = s->uD0 != 0;
    if (!v) v = s->uD8 != 0;
    u8 b = v;
    C_008621F8* t = b ? D_00945DD0 : D_00945D80;
    return t[i];
}
