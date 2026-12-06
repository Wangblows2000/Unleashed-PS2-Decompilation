#include "common.h"
struct H { char pad[4]; s16 sz; };
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
extern void* D_00872F58;
extern "C" u8 D_007C2DC0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpSphereShape_Construct(H* p, f32 r);
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
extern "C" void* func_000D6BD0(int);
struct Q { u8 b[0x10]; };
struct CC_CCharacterProxy { u8 b[0x1B0]; void* operator new(unsigned int n) { return func_000D6BD0(n); } CC_CCharacterProxy(BB* owner, void* shape, Q* pos, Q* rot, s32 f, const CVector_MORAY& d); };
extern "C" void func_00213000(void* o, f32 v);
extern "C" void func_00213010(void* o);
extern "C" void func_002115A0(void* o, const CVector_MORAY& v);
extern "C" void func_00211700(void* o, void* d);
class S : public BA, public BB {
public:
    u8 p24[0x520 - 0x24]; Q m520; Q m530; u8 p540[0x5D8 - 0x540]; void* m5D8; CC_CCharacterProxy* m5DC;
    void f(f32 r);
    Q* pos() { return &m520; }
    Q* rot() { return &m530; }
};
void S::f(f32 r) {
    H* p = func_00552A30(D_00872F58, 0x20, 0x26);
    p->sz = 0x20;
    if (p) p = (H*)hkpSphereShape_Construct(p, r);
    m5D8 = p;
    s32 fl = func_001FEE70(CC_001FE690(), CC_001FE960(0xB));
    m5DC = new CC_CCharacterProxy(this, m5D8, pos(), rot(), fl, CVector_MORAY(0.0f, 0.0f, 0.0f));
    func_00213000(m5DC, 0.1f);
    func_00213010(m5DC);
    func_002115A0(m5DC, CVector_MORAY(0.0f, 0.0f, 0.0f));
    func_00211700(m5DC, D_007C2DC0);
}
