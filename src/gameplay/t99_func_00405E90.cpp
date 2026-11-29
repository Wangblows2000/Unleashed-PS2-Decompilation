#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Q16 { char b[0x10]; };
struct Ray { s32 w; };
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern void* D_00872F48;
extern s32 D_00872FAC;
extern "C" void* func_001ECFA0(void*);
extern "C" void func_00201E80(Ray*, void*);
extern "C" s32 func_00201E90(Ray*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, s32);
struct CC_001FE690 { char b[0x10]; CC_001FE690(); };
struct CC_001FE960 { char b[0x10]; CC_001FE960(s32); };
extern "C" s32 func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" s32 func_00405E90(C_0084A2C0* p, f32 h) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c(*p);
    c.y += 1.0f;
    C_0084A2C0 d = func_000ED300(c, C_0084A2C0(0.0f, h, 0.0f));
    Ray r;
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if (func_00201E90(&r, &b, &a, &c, &d, D_00872FAC)) return 0;
    if (func_00201E90(&r, &b, &a, &c, &d, func_001FEE70(CC_001FE690(), CC_001FE960(0x1E)))) return 1;
    return 0;
}
