#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* v);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct Sub_00234E40 { char pad[0x10]; CVector v; };
class O_00234E40 {
public:
    s32 f0; s32 f4; s32 f8; s32 fC;
    Sub_00234E40 s;
    char pad[0x40];
    CVector w;
    O_00234E40(s32 a);
};
O_00234E40::O_00234E40(s32 a) : f0(a), f4(0), f8(0) {}
