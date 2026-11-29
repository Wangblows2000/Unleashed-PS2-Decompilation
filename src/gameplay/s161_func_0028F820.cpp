#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
class CC_0028F820 {
public:
    u8 a, b; char pad[2]; f32 c; char pad2[8];
    C_0084A2C0 v;
    f32 d, e, f; s32 g;
    CC_0028F820();
};
CC_0028F820::CC_0028F820() : a(1), b(1), c(24.0f), v(9.5f, 0.0f, -11.5393724f), d(0.3f), e(2.8f), f(0.1f), g(0) {}
