#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct O {
    u8 p0[0x520]; V v520; u8 p1[0xA18 - 0x530]; s32 uA18; u8 p2[0xA48 - 0xA1C]; s32 uA48;
    u8 p3[0xA80 - 0xA4C]; V vA80; u8 p4[0xB04 - 0xA90]; f32 fB04; u8 p5[0xD94 - 0xB08]; s32 uD94;
    u8 p6[0xDA8 - 0xD98]; f32 fDA8; f32 fDAC;
};
struct S { u8 p0[0x5C]; f32 f5C; f32 f60; s32 u64; s32 u68; u8 p1[4]; V v70; };
extern "C" {
extern u8 D_007EDAB0[];
extern u8 D_007EDAF0[];
O* func_00164070(S*);
f32* func_00164090(S*);
V func_000ED2F0(const V&, const V&);
f32 func_001F93B0(const V*);
f32 func_001F93A0(const V*);
void Vec3_Normalize(V*);
s32 func_0037F170(O*);
s32 func_00278A50(O*);
void func_00380570(O*, s32, s32);
void func_0037F060(O*, f32, s32, s32, s32);
void func_0037E400(O*, void*);
s32 func_00380660(O*);
}
extern "C" void func_00385600(S* self) {
    O* o = func_00164070(self);
    s32 st = o->uD94;
    if (o->uA18) {
        o->vA80.x *= 0.9f;
        o->vA80.z *= 0.9f;
    }
    self->f5C += 0.016666668f * *func_00164090(self);
    if (o->uA18) {
        if (self->u68) {
            self->f60 += 0.016666668f * *func_00164090(self);
            V d = func_000ED2F0(o->v520, self->v70);
            d.y = 0.0f;
            f32 r = o->fDA8;
            if (self->f60 > 1.0f || func_001F93B0(&d) >= r * r) self->u68 = 0;
        }
        if (self->u68) {
            V c(o->vA80);
            c.y = 0.0f;
            Vec3_Normalize(&c);
            o->vA80.x = c.x * o->fDAC;
            o->vA80.z = c.z * o->fDAC;
        }
    }
    if (func_0037F170(o)) {
        if (self->u64 == 0) {
            if (func_00278A50(o)) {
                if (st == 0 || st == 3) {
                    if (!self->u68) self->u64 = 1;
                } else if (st == 2) {
                    if (o->uA18) {
                        if (o->uA48) func_00380570(o, 0x81CAE, 0);
                        func_0037F060(o, 1.0f, 5, 0, 0);
                        self->u64 = 1;
                    }
                } else if (o->uA18) {
                    func_00380570(o, 0x81CAE, 0);
                    self->u64 = 1;
                }
            } else if (st == 2) {
                if (o->uA18) {
                    func_0037E400(o, D_007EDAF0);
                    return;
                }
            } else {
                func_0037E400(o, D_007EDAF0);
                return;
            }
        } else if (self->u64 == 1) {
            func_0037E400(o, D_007EDAB0);
            return;
        }
    }
    if (st == 1) {
        if (func_001F93A0(&o->vA80) >= 10.0f && self->f5C > 0.15f) {
            if (func_00380660(o)) return;
        }
    }
    if (o->uA48 && !o->uA18) o->fB04 = 30.0f;
}
