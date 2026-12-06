#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct EnmNighParams0090F8F0 {
    u8 pad0[0x2C];
    s32 i2C;
    f32 f30, f34, f38, f3C, f40;
    s32 i44;
    s32 i48;
    s32 i4C;
    f32 f50, f54;
    s32 i58;
    f32 f5C, f60;
    u8 pad64[4];
    s32 i68, i6C, i70, i74;
};
extern "C" void* EnmTitan_Construct_ENM_NIGH(void* self, EnmNighParams0090F8F0* p);
static inline void* create(u32 n, EnmNighParams0090F8F0* p) {
    void* m = func_000D6BD0(n);
    if (m != 0) m = EnmTitan_Construct_ENM_NIGH(m, p);
    return m;
}

extern "C" void* func_0090F8F0(void* arg) {
    EnmNighParams0090F8F0 p;
    func_00265B20(&p, 0x78, 0x20000019, arg);
    p.f30 = 1.0f;
    p.i2C = 0;
    p.i48 = 0;
    p.f34 = 5.0f;
    p.i44 = 1;
    p.i4C = 0;
    p.f3C = 1.0f;
    p.i68 = 0;
    p.i6C = 0;
    p.f38 = 5.0f;
    p.i70 = 0;
    p.f5C = 0.1f;
    p.f60 = 0.1f;
    p.i58 = 7;
    p.i74 = 0;
    p.f40 = 1.0f;
    p.f54 = 8.0f;
    p.f50 = 20.0f;
    return create(0x11A0, &p);
}
