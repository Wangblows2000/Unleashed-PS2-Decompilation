#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct G { s32 a; s32 b; u8 c; };
struct R { s32 a; };
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32); };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520; u8 p1[0xA88 - 0x530]; s32 uA88; u8 p2[0xAD0 - 0xA8C]; s32 uAD0; u8 p3[0xAF0 - 0xAD4];
    CVector_PHOENIX uAF0; CVector_PHOENIX uB00; u8 p4[0xBBC - 0xB10]; s32 uBBC; u8 p5[0xCC0 - 0xBC0]; CVector_PHOENIX uCC0;
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" CVector_PHOENIX D_009A0110;
extern "C" CVector_PHOENIX D_009A0130;
extern "C" CVector_PHOENIX D_009A00F0;
extern "C" void* D_00872F48;
extern G D_0099EB40[];
extern G D_0099EC30[];
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" void Vec3_Normalize(CVector_PHOENIX*);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
extern "C" s32 func_001ECFA0(void*);
extern "C" void func_00201E80(R*, s32);
extern "C" s32 func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" s32 func_00201E90(R*, CVector_PHOENIX*, CVector_PHOENIX*, CVector_PHOENIX*, CVector_PHOENIX*, s32);
static inline s32 mask() { return func_001FEE70(CC_001FE690(), CC_001FE960(0xB)); }
extern "C" void func_0098E5D0(O*, s32, s32, s32, f32);
extern "C" void func_00990E00(O*, f32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_009913B0(O*);
extern "C" void func_0098D240(O* s) {
    R r;
    func_00984190(D_009A0110, D_007C2DD0);
    func_00984190(s->uAF0, s->u520);
    CVector_PHOENIX dir(s->uCC0);
    dir.y = 0.0f;
    Vec3_Normalize(&dir);
    func_001F94D0(&dir, 50.0f);
    func_00984190(D_009A0130, CVector_PHOENIX(s->uAF0.x + dir.x, -50.0f, s->uAF0.z + dir.z));
    CVector_PHOENIX a;
    CVector_PHOENIX b;
    CVector_PHOENIX c;
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if ((u8)func_00201E90(&r, &b, &a, &s->uAF0, &D_009A0130, mask())) {
        func_00984190(D_009A0130, b);
    }
    func_00984190(s->uB00, func_00984D10(D_009A0130, s->u520));
    func_00984190(D_009A0110, s->uB00);
    s->uAD0 = 0;
    func_0098E5D0(s, 0x15, 0, 0, 0.2f);
    func_00990E00(s, 5.0f);
    G* g = D_0099EB40;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &s->u520, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
    g = D_0099EC30;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &s->u520, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
    func_009913B0(s);
    if (s->uA88 == 2) s->uBBC = 4;
    else s->uBBC = 2;
    func_00984190(D_009A00F0, D_007C2DD0);
}
