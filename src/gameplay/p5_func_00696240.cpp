#include "common.h"

struct V4 {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
    V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0) {}
};

class UnkVirt_00696240 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(s32);
};

class CC_hkpBoxShape;
extern "C" void func_00108E40(void*, CC_hkpBoxShape*, f32, f32, f32);

struct S_00696240 {
    u8 p0[0xC0];
    u8 uC0[0x19C - 0xC0];
    f32 x;
    f32 y;
    f32 z;
    CC_hkpBoxShape* shape;
};

extern "C" void* D_00872F58;
extern "C" s32 D_00872FA0;
extern "C" void* func_00552A30(void*, s32, s32);
class CC_hkpBoxShape {
public:
    char pad[0x30];
    CC_hkpBoxShape(const V4& h, f32 r);
    void* operator new(unsigned int n) {
        char* p = (char*)func_00552A30(D_00872F58, n, 0x26);
        *(u16*)(p + 4) = n;
        return p;
    }
};

extern "C" UnkVirt_00696240* func_001090D0(S_00696240*, s32);
extern "C" void func_00215630(UnkVirt_00696240*, s32);
extern "C" void func_002152F0(UnkVirt_00696240*, u8*);

extern "C" void func_00696240(S_00696240* s) {
    s->shape = new CC_hkpBoxShape(V4(s->x, s->y, s->z), 0.05f);
    func_00108E40(s, s->shape, 1.0f, 0.5f, 0.4f);
    func_00215630(func_001090D0(s, 0), 0);
    func_001090D0(s, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(s, 0), s->uC0);
}
