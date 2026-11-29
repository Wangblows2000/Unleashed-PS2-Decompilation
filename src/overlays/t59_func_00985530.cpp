#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0086F788 {
public:
    f32 x, y, z;
    C_0086F788() { func_001F94C0(this); }
    virtual ~C_0086F788() {}
};
struct T { u8 pad[0x18]; s32 on; };
struct S { u8 pad[0xEDC]; T* t[2][3]; };
extern "C" void func_00985680(S*, C_0086F788*, C_0086F788*, C_0086F788*, C_0086F788*, s32, s32);
extern "C" void func_003F9040(T*, C_0086F788*, C_0086F788*, C_0086F788*, C_0086F788*);
extern "C" void func_003F8F20(T*, f32);
extern "C" void func_00985530(S* s, f32 f) {
    C_0086F788 a, b, c, d;
    for (s32 n = 0; n < 2; n++) {
        for (s32 i = 0; i < 3; i++) {
            if (s->t[n][i]->on) {
                func_00985680(s, &a, &b, &c, &d, n, i);
                func_003F9040(s->t[n][i], &a, &b, &c, &d);
                func_003F8F20(s->t[n][i], f);
            }
        }
    }
}
