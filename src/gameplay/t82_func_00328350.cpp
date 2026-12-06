#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
extern "C" CVector func_000DB420(CVector*, const CVector*);
struct P_00328350 {
    s32 w0, w4, w8, wC;
    s8 b10; u8 b11, b12, b13, b14, b15; s8 b16; u8 b17;
    f32 f18[2];
};
struct CC_CVector_49 {
    P_00328350 p;
    CVector v;
    CC_CVector_49();
};
extern "C" void func_002F3740(CC_CVector_49*, int);
struct T_00328350 { s16 a; s16 b; char pad[16]; };
extern "C" T_00328350 D_007D4654[];
extern "C" int func_00328350(char* self, char* o) {
    CC_CVector_49 l;
    func_002F3740(&l, 1);
    s32 i = *(s32*)(self + 0x1A0);
    l.p.w4 = D_007D4654[i].b;
    l.p.w8 = D_007D4654[i].a;
    CC_CVector_49* d = *(CC_CVector_49**)(o + 0x10);
    d->p = l.p;
    func_000DB420(&d->v, &l.v);
    return 1;
}
