#include "common.h"
struct C_0086CAC8 {
    f32 x, y, z;
    virtual ~C_0086CAC8() {}
};
class UnkVirt_00989C20 {
public:
    char pad[0x1C];
    virtual void v0(); virtual f32 v1();
};
class S : public UnkVirt_00989C20 {
public:
    u8 p20[0x9E0 - 0x20]; C_0086CAC8 v9E0; u8 p9F0[0xCA0 - 0x9F0]; C_0086CAC8 vCA0;
};
extern "C" C_0086CAC8 func_00985B10(const C_0086CAC8*, const C_0086CAC8*);
extern "C" f32 func_001F93A0(C_0086CAC8*);
extern "C" f32 func_001F7E20();
extern "C" f32 func_0098CB80(S*);
extern "C" f32 func_00989C20(S* s) {
    C_0086CAC8 a = func_00985B10(&s->vCA0, &s->v9E0);
    a.y = 0.0f;
    f32 d = func_001F93A0(&a) - 5.0f;
    f32 r = 24.0f / func_001F7E20();
    f32 p = func_0098CB80(s);
    f32 res = d / (p * s->v1());
    return res + r;
}
