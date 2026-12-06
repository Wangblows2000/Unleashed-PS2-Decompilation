#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Q16 { char b[0x10]; };
struct Ray { s32 w; };
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern void* D_00872F48;
extern s32 D_00872FAC;
extern "C" void* func_001ECFA0(void*);
extern "C" void func_00201E80(Ray*, void*);
extern "C" s32 func_00201E90(Ray*, CVector*, CVector*, CVector*, CVector*, s32);
struct CC_001FE690 { char b[0x10]; CC_001FE690(); };
struct CC_001FE960 { char b[0x10]; CC_001FE960(s32); };
extern "C" s32 func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" s32 func_00405E90(CVector* p, f32 h) {
    CVector a;
    CVector b;
    CVector c(*p);
    c.y += 1.0f;
    CVector d = func_000ED300(c, CVector(0.0f, h, 0.0f));
    Ray r;
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if (func_00201E90(&r, &b, &a, &c, &d, D_00872FAC)) return 0;
    if (func_00201E90(&r, &b, &a, &c, &d, func_001FEE70(CC_001FE690(), CC_001FE960(0x1E)))) return 1;
    return 0;
}
