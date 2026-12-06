#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001FA490(void*, void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" CVector func_000DB420(const CVector& a, const CVector& b);
extern "C" CVector D_007C2DD0;
extern "C" char D_007C2DE0[];
extern "C" s32 D_00815CA0[4];
class CC_CVector_77 {
public:
    s32 w0, w4, w8, wC;
    s32 t[4];
    s32 f20;
    u8 f24;
    char pad25[0x30 - 0x25];
    CVector m30;
    CVector m40;
    char m50[0x40];
    f32 f90;
    u8 f94;
    char pad95[0x1D8 - 0x95];
    s32 f1D8;
    CC_CVector_77();
};
CC_CVector_77::CC_CVector_77() {
    w0 = 0; w4 = 0; w8 = 0; wC = 0;
    for (int i = 0; i < 4; i++) t[i] = -1;
    f20 = D_00815CA0[0];
    f24 = 0;
    func_000DB420(m30, D_007C2DD0);
    func_000DB420(m40, CVector(1.0f, 1.0f, 1.0f));
    func_001FA490(m50, D_007C2DE0);
    f90 = 1.0f;
    f94 = 1;
    f1D8 = 0;
}
