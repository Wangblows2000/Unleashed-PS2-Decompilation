// SYMBOL: *
#include "common.h"
extern "C" u8 D_0084A2C0[];
struct CD_000DB3D0 {
    f32 x, y, z;
    void* vt;
    CD_000DB3D0(f32 a, f32 b, f32 c) { vt = D_0084A2C0; x = a; y = b; z = c; }
    ~CD_000DB3D0();
};
struct UnkArgA { UnkArgA() {} };
struct UnkArgB { UnkArgB() {} };
struct CO_000FC6E0_000FC700 {
    u8 unk[0x10];
    CO_000FC6E0_000FC700(const UnkArgA& a, const UnkArgB& b);
    ~CO_000FC6E0_000FC700();
};
CD_000DB3D0 D_00880F30(0.0f, 0.0f, 1.0f);
CD_000DB3D0 D_00880F50(-1.0f, 0.0f, 0.0f);
CO_000FC6E0_000FC700 D_00880F70 = CO_000FC6E0_000FC700(UnkArgA(), UnkArgB());
CD_000DB3D0 D_00880F90(0.0f, 1.0f, 0.0f);
