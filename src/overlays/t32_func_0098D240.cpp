#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0086BA78 {
public:
    f32 x, y, z;
    C_0086BA78() { func_001F94C0(this); }
    C_0086BA78(const C_0086BA78& o) { func_001F9760(this, &o); }
    C_0086BA78(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086BA78() {}
};
struct G { s32 a; s32 b; u8 c; };
struct R { s32 a; };
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32); };
struct O {
    u8 p0[0x520]; C_0086BA78 u520; u8 p1[0xA88 - 0x530]; s32 uA88; u8 p2[0xAD0 - 0xA8C]; s32 uAD0; u8 p3[0xAF0 - 0xAD4];
    C_0086BA78 uAF0; C_0086BA78 uB00; u8 p4[0xBBC - 0xB10]; s32 uBBC; u8 p5[0xCC0 - 0xBC0]; C_0086BA78 uCC0;
};
extern "C" C_0086BA78 D_007C2DD0;
extern "C" C_0086BA78 D_009A0110;
extern "C" C_0086BA78 D_009A0130;
extern "C" C_0086BA78 D_009A00F0;
extern "C" void* D_00872F48;
extern G D_0099EB40[];
extern G D_0099EC30[];
extern "C" C_0086BA78 func_00984190(C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_00984D10(const C_0086BA78& a, const C_0086BA78& b);
extern "C" void Vec3_Normalize(C_0086BA78*);
extern "C" void func_001F94D0(C_0086BA78*, f32);
extern "C" s32 func_001ECFA0(void*);
extern "C" void func_00201E80(R*, s32);
extern "C" s32 func_001FEE70(const CC_001FE690&, const CC_001FE960&);
extern "C" s32 func_00201E90(R*, C_0086BA78*, C_0086BA78*, C_0086BA78*, C_0086BA78*, s32);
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
    C_0086BA78 dir(s->uCC0);
    dir.y = 0.0f;
    Vec3_Normalize(&dir);
    func_001F94D0(&dir, 50.0f);
    func_00984190(D_009A0130, C_0086BA78(s->uAF0.x + dir.x, -50.0f, s->uAF0.z + dir.z));
    C_0086BA78 a;
    C_0086BA78 b;
    C_0086BA78 c;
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
