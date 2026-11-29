#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001FA490(void*, void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" char D_007C2DE0[];
extern "C" s32 D_00815CA0[4];
class CC_00406110 {
public:
    s32 w0, w4, w8, wC;
    s32 t[4];
    s32 f20;
    u8 f24;
    char pad25[0x30 - 0x25];
    C_0084A2C0 m30;
    C_0084A2C0 m40;
    char m50[0x40];
    f32 f90;
    u8 f94;
    char pad95[0x1D8 - 0x95];
    s32 f1D8;
    CC_00406110();
};
CC_00406110::CC_00406110() {
    w0 = 0; w4 = 0; w8 = 0; wC = 0;
    for (int i = 0; i < 4; i++) t[i] = -1;
    f20 = D_00815CA0[0];
    f24 = 0;
    func_000DB420(m30, D_007C2DD0);
    func_000DB420(m40, C_0084A2C0(1.0f, 1.0f, 1.0f));
    func_001FA490(m50, D_007C2DE0);
    f90 = 1.0f;
    f94 = 1;
    f1D8 = 0;
}
