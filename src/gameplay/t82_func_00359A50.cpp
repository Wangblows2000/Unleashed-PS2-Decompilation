#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0*);
struct P_00359A50 {
    s32 w0, w4, w8, wC;
    s8 b10; u8 b11, b12, b13, b14, b15; s8 b16; u8 b17;
    f32 f18[2];
};
struct CC_002F36C0 {
    P_00359A50 p;
    C_0084A2C0 v;
    CC_002F36C0();
};
extern "C" void func_002F3740(CC_002F36C0*, int);
struct T_00359A50 { s16 a; s16 b; char pad[24]; };
extern "C" T_00359A50 D_007E99F4[];
extern "C" int func_00359A50(char* self, char* o) {
    CC_002F36C0 l;
    func_002F3740(&l, 1);
    s32 i = *(s32*)(self + 0x1A0);
    l.p.w4 = D_007E99F4[i].b;
    l.p.w8 = D_007E99F4[i].a;
    CC_002F36C0* d = *(CC_002F36C0**)(o + 0x10);
    d->p = l.p;
    func_000DB420(&d->v, &l.v);
    return 1;
}
