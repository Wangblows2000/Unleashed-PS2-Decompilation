#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct Q { f32 x, y, z, w; };
struct M { u8 b[0x40]; };
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FEA90 { u8 b[0x10]; CC_001FEA90(s32 a, s32 b, s32 c); };
class O {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(s32 f);
};
extern void* D_00872F58;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCapsuleShape_Construct(H* p, const V4& a, const V4& b, f32 r);
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FEA90& b);
extern "C" CVector_MORAY func_001F9D00(const M&);
extern "C" Q func_001F8B90(const M&);
extern "C" void func_00212DD0(O* o, const CVector_MORAY& v);
extern "C" void func_00211690(O* o, const Q& v);
extern "C" void func_0020F470(O* o, f32 v);
class S {
public:
    u8 p0[0x1C];
    virtual void w0();
    virtual f32 w1();
    u8 p20[0xC0 - 0x20]; M uC0;
    u8 p100[0x200 - 0x100]; void* u200;
};
extern "C" void func_001096B0(S* s, void* p);
extern "C" O* func_00109970(S* s, s32 i);
extern "C" void func_00996860(S* s) {
    H* p = func_00552A30(D_00872F58, 0x40, 0x26);
    p->sz = 0x40;
    if (p) {
        V4 b(0.0f, 2.0f, 0.0f, 0.0f);
        V4 a(0.0f, 0.5f, 0.0f, 0.0f);
        p = (H*)hkpCapsuleShape_Construct(p, a, b, 0.5f);
    }
    s->u200 = p;
    func_001096B0(s, p);
    func_00109970(s, 0)->v3(func_001FEE70(CC_001FE690(), CC_001FEA90(0xB, 0x12, 0x10)));
    func_00212DD0(func_00109970(s, 0), func_001F9D00(s->uC0));
    func_00211690(func_00109970(s, 0), func_001F8B90(s->uC0));
    func_0020F470(func_00109970(s, 0), s->w1());
}
