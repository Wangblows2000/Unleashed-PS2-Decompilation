#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0086BA78 {
public:
    f32 x, y, z;
    C_0086BA78() { func_001F94C0(this); }
    virtual ~C_0086BA78() {}
};
struct Q { u8 b[0x40]; };
struct O {
    u8 p0[0x520]; C_0086BA78 u520; C_0086BA78 u530; u8 p1[0xA18 - 0x540]; void* uA18[0xF];
    f32 uA54; f32 uA58; u8 p3[4]; f32 uA60; u8 p4[0xA6C - 0xA64]; s32 uA6C; u8 p4b[0xAE0 - 0xA70];
    C_0086BA78 uAE0; u8 p5[0x10]; C_0086BA78 uB00; C_0086BA78 uB10; u8 p6[0xCC0 - 0xB20]; C_0086BA78 uCC0;
};
extern "C" Q D_007C2DE0;
extern "C" s32 func_00322280(void*);
extern "C" void func_00322920(void*, s32, s32, f32);
extern "C" f32 func_003228A0(void*);
extern "C" void func_00322870(void*, f32);
extern "C" void func_003225D0(void*, f32, Q*);
extern "C" C_0086BA78 func_001F9D00(const Q&);
extern "C" C_0086BA78 func_001F9C80(const Q&);
extern "C" C_0086BA78 func_00984190(C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_00984D10(const C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_00984D00(const C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_001F93C0(const C_0086BA78& a);
extern "C" void func_001F94D0(C_0086BA78*, f32);
extern "C" f32 func_001F94F0(C_0086BA78*, C_0086BA78*);
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001F9E80(Q*, C_0086BA78*);
extern "C" void func_00278C80(O*, C_0086BA78*, C_0086BA78*, f32, f32, f32);
extern "C" void func_00987910(O*, C_0086BA78*, C_0086BA78*);
extern "C" s32 func_009883E0(O* s, s32 a1) {
    void* p = s->uA18[s->uA6C];
    if (func_00322280(p)) {
    Q bone;
    C_0086BA78 v;
    f32 f = s->uA60;
    if (s->uA58 == 0.0f) f = -f;
    func_00322920(p, a1, 1, f);
    s->uA54 = func_003228A0(p);
    func_00322870(p, s->uA54);
    func_003225D0(p, s->uA54, &bone);
    func_00984190(v, func_001F9D00(bone));
    C_0086BA78 dir = func_00984D10(v, s->u520);
    func_00984190(dir, func_001F93C0(dir));
    func_001F94D0(&dir, s->uA60);
    func_00984190(s->uB00, s->uB10);
    f32 d = func_001F94F0(&v, &s->u520);
    if (d > 10.0f) {
        func_00984190(s->uB10, func_00984D00(func_00984D00(dir, s->uB00), s->uCC0));
    } else {
        func_00984190(s->uB10, dir);
    }
    func_00984190(s->uB10, func_001F93C0(s->uB10));
    func_001F94D0(&s->uB10, s->uA60);
    {
    C_0086BA78 v2;
    func_00984190(v2, func_00984D10(s->u520, s->uAE0));
    v2.y = 0.0f;
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    func_001F9E80(&m, &s->u530);
    func_00984190(s->uCC0, func_001F9C80(m));
    func_00278C80(s, &v2, &s->uCC0, 0.5f, 4.0f, 10.0f);
    func_00987910(s, &v2, &s->uCC0);
    }
    if (d < 12.0f) return 1;
    }
    return 0;
}
