#include "common.h"
struct S92C450 { u8 raw[0x10]; };
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(const S92C450* in);
    virtual ~C_008621F8() {}
};
extern "C" void func_00517E30(C_008621F8* out, const S92C450* in);
inline C_008621F8::C_008621F8(const S92C450* in) {
    func_00517E30(this, in);
}
extern "C" void func_001FA490(void* out, const void* in);
struct M92C450 {
    f32 m[16];
    M92C450(const void* src) { func_001FA490(this, src); }
};
struct Q92C450 { f32 x, y, z, w; Q92C450(const Q92C450& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct CC_00322180 { u8 raw[0x50]; CC_00322180(); };
class CO_0092C5C0_0092B5B0 {
public:
    u8 raw[8];
    CO_0092C5C0_0092B5B0(CC_00322180* p);
    ~CO_0092C5C0_0092B5B0();
};
struct O92C450 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x520 - 0x4D0];
    u8 unk520[0x10];
    Q92C450 unk530;
    u8 pad540[0x99C - 0x540];
    S92C450 unk99C;
    u8 pad9AC[0xA7C - 0x9AC];
    void* unkA7C;
    u8 padA80[0xB04 - 0xA80];
    f32 unkB04;
};
extern "C" u8 D_007C2DE0[];
extern "C" void func_0092C590(CO_0092C5C0_0092B5B0* x, void** p);
extern "C" void func_001FA0B0(void* m, const C_008621F8& v);
extern "C" void func_001F9E80(void* m, const Q92C450& q);
extern "C" void func_00322290(void* p, s32 a, void* m);
extern "C" void func_003227C0(void* p, f32 t, M92C450* m);
extern "C" C_008621F8 func_001F9D00(void* src);
extern "C" C_008621F8 func_008CF260(void* a, const C_008621F8& b);
extern "C" void func_0092C450(O92C450* self, s32 arg) {
    {
        CO_0092C5C0_0092B5B0 x(new CC_00322180());
        func_0092C590(&x, &self->unkA7C);
    }
    func_001FA490(self->unk4D0, D_007C2DE0);
    func_001FA0B0(self->unk4D0, C_008621F8(&self->unk99C));
    func_001F9E80(self->unk4D0, Q92C450(self->unk530));
    func_00322290(self->unkA7C, arg, self->unk4D0);
    M92C450 m(D_007C2DE0);
    self->unkB04 = 0.0f;
    func_003227C0(self->unkA7C, self->unkB04, &m);
    func_008CF260(self->unk520, func_001F9D00(&m));
}
