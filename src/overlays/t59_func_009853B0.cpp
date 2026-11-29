#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0086F788 {
public:
    f32 x, y, z;
    C_0086F788() { func_001F94C0(this); }
    virtual ~C_0086F788() {}
};
struct S { u8 pad[0xEDC]; s32 t[1][3]; };
extern "C" void func_00985680(S*, C_0086F788*, C_0086F788*, C_0086F788*, C_0086F788*, s32, s32);
extern "C" void func_003F8F70(s32, f32, C_0086F788*, C_0086F788*, C_0086F788*, C_0086F788*, s32);
extern "C" void func_009853B0(S* s, s32 n) {
    C_0086F788 a, b, c, d;
    for (s32 i = 0; i < 3; i++) {
        func_00985680(s, &a, &b, &c, &d, n, i);
        func_003F8F70(s->t[n][i], 3.0f, &a, &b, &c, &d, 1);
    }
}
