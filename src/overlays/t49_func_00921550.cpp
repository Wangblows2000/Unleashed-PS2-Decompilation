#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(u8* cam);
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct M_00921550 { f32 m[16]; M_00921550() {} };
class UnkVirt_00921550 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual u8* v10();
};
struct Snd_00921550 { u8 pad[0x6F8]; void* p6F8; };
struct O_00921550 {
    u8 pad0[0xA80];
    void* pA80;
    u8 padA84[0x1654 - 0xA84];
    s32 i1654;
    u8 pad1658[0x1660 - 0x1658];
    C_008621F8 v1660;
    C_008621F8 v1670;
    u8 pad1680[0x10];
    C_008621F8 v1690;
    C_008621F8 v16A0;
    C_008621F8 v16B0;
    C_008621F8 v16C0;
};
extern "C" Snd_00921550* D_00872CE8;
extern "C" UnkVirt_00921550* D_00872CAC;
extern "C" s32 func_00298870(void* p, s32 a);
extern "C" void func_00298C50(void* p, s32 id, s32 n);
extern "C" void func_00238480(void* p, C_008621F8* v);
extern "C" M_00921550 func_005182E0(void* p);
extern "C" void func_00517E30(C_008621F8* out, void* in);
extern "C" C_008621F8 func_001F9C80(const M_00921550* m);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* v);
extern "C" C_008621F8 func_00920F40(O_00921550* self);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8* a, const C_008621F8* b);
extern "C" f32 func_001F93A0(const C_008621F8* v);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_0091F990(O_00921550* self, const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
inline C_008621F8::C_008621F8(u8* cam) {
    func_00517E30(this, cam + 0xAC);
}
extern "C" void func_00921550(O_00921550* self) {
    if (self->i1654 != -1) return;
    void* snd = D_00872CE8->p6F8;
    if (!snd) return;
    self->i1654 = func_00298870(snd, 2);
    func_00298C50(snd, self->i1654, 1);
    C_008621F8 a;
    func_00238480(self->pA80, &a);
    u8* cam = D_00872CAC->v10();
    M_00921550 m = func_005182E0(cam + 0x100);
    C_008621F8 p(cam);
    C_008621F8 t = func_008D0870(func_008CF250(func_001F93C0(&func_001F9C80(&m)), func_001F93A0(&func_008D0AE0(&C_008621F8(cam), &func_00920F40(self)))), p);
    func_008CF260(&self->v1660, func_0091F990(self, func_008D0AE0(&p, &a), C_008621F8(0.0f, 1.0f, 0.0f)));
    func_008CF260(&self->v1670, func_0091F990(self, func_008D0AE0(&t, &a), C_008621F8(0.0f, 1.0f, 0.0f)));
    u8 b = func_0091F990(self, func_001F9C80(&m), C_008621F8(0.0f, 1.0f, 0.0f)).z > 0.0f;
    if (b) {
        self->v1670.z = self->v1670.z - 2.0f * (self->v1670.z - self->v1660.z);
    }
    func_008CF260(&self->v1690, func_008CF260(&self->v16B0, self->v1660));
    func_008CF260(&self->v16A0, func_008CF260(&self->v16C0, self->v1670));
}
