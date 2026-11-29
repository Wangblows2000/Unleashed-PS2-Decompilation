#include "common.h"
struct C_0086D618 {
    f32 x, y, z;
    C_0086D618();
    C_0086D618(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0086D618(const C_0086D618& o);
    virtual ~C_0086D618() {}
};
extern "C" void func_001F94C0(C_0086D618*);
extern "C" void func_001F9760(C_0086D618*, const C_0086D618*);
inline C_0086D618::C_0086D618() { func_001F94C0(this); }
inline C_0086D618::C_0086D618(const C_0086D618& o) { func_001F9760(this, &o); }
struct Q { f32 v[4]; };
extern "C" void func_001F97A0(Q*, const C_0086D618*);
struct G1 { u8 p[0x6F8]; void* t; };
struct G2 { u8 p[0xD0]; C_0086D618 v; };
extern "C" G1* D_00872CE8;
extern "C" G2* D_00872F48;
struct S { u8 p0[0xC78]; s32 wC78; f32 fC7C; f32 fC80; f32 fC84; f32 fC88; };
extern "C" f32 func_00518920(s32);
extern "C" f32 func_005189C0(s32);
extern "C" void func_001F94D0(C_0086D618*, f32);
extern "C" C_0086D618 func_00986320(S*, C_0086D618);
extern "C" C_0086D618 func_009861C0(const void*, const void*);
extern "C" C_0086D618 func_00985180(const void*, const void*);
extern "C" void func_00298CE0(void*, s32, Q*, Q*, Q*, f32);
extern "C" void func_00988050(S* s) {
    void* t = D_00872CE8->t;
    if (t == 0) return;
    Q qc;
    Q qd;
    Q qe;
    C_0086D618 a(D_00872F48->v);
    f32 sn = func_00518920((s32)(182.04445f * s->fC7C));
    C_0086D618 b(func_005189C0((s32)(182.04445f * s->fC7C)), 0.0f, sn);
    func_001F94D0(&b, s->fC80);
    C_0086D618 c;
    C_0086D618 d;
    C_0086D618 e;
    func_00985180(&c, &func_009861C0(&a, &func_00986320(s, b)));
    func_00985180(&d, &C_0086D618(0.0f, 1.0f, 0.0f));
    func_00985180(&e, &a);
    c.y += s->fC84;
    e.y += s->fC88;
    func_001F97A0(&qe, &e);
    func_001F97A0(&qd, &d);
    func_001F97A0(&qc, &c);
    func_00298CE0(t, s->wC78, &qc, &qd, &qe, -1.0f);
}
