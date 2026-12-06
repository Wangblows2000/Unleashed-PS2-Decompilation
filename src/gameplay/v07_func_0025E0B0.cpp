#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 CV;
struct Q { f32 x, y, z, w; };
struct Xf { f32 t[4]; Q r; f32 s[4]; };
struct K { char p[0xC]; f32 f; };
struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(f32, void*, s32*);
    char p0[4]; f32 x8; char p1[0x1C - 0xC]; K** x1C; char p2[0x34 - 0x20]; s32 x34; s32 x38; char p3[0x78 - 0x3C]; s32 x78;
};
class UnkVirt_0025E0B0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(f32); virtual void v8(s32, s32);
};
struct S {
    char p0[4]; s32 x4; char p1[0x20 - 0x8]; u32 x20; char p2[0x2C - 0x24]; UnkVirt_0025E0B0* x2C; void* x30; char p3[0x40 - 0x34];
    Obj** x40; s32 x44; s32 x48; char p4[0x60 - 0x4C]; s32 x60; s32 x64[4]; s32 x74; s32 x78; char p5[0x84 - 0x7C]; f32 x84;
    char p6[0x8F - 0x88]; u8 x8F; f32 x90; char p7[0xA0 - 0x94]; char xA0[0x10]; Q xB0;
};
extern "C" void func_005447E0(void*, f32, Xf*);
extern "C" CV func_001F11E0(Xf*);
extern "C" CV func_000DB420(void*, const CV&);
extern "C" Q func_001F1290(Q*);
extern "C" f32 func_002600C0(S*);
extern "C" f32 func_00260100(S*);
extern "C" s32* func_005463E0(void*);
extern "C" void func_0025E3F0(S*, f32);
static inline int chk(s32& st, Obj* o) { int r; s32 v = o->x38; if (st > 0) r = 1; else { if (v > 0) st = v; r = 0; } return r; }
extern "C" int NNhkMotionObject_vfunc04(S* self, f32 dt)
{
    int res = 0;
    s32 st = 0;
    if (!self->x4) return 0;
    void* out;
    Xf xf;
    self->x84 = dt / 60.0f;
    xf.t[3] = 0.0f; xf.t[2] = 0.0f; xf.t[1] = 0.0f; xf.t[0] = 0.0f;
    xf.r.x = 0.0f; xf.r.y = 0.0f; xf.r.z = 0.0f; xf.r.w = 1.0f;
    xf.s[0] = 1.0f; xf.s[1] = 1.0f; xf.s[2] = 1.0f; xf.s[3] = 1.0f;
    func_005447E0(self->x2C, self->x84, &xf);
    func_000DB420(self->xA0, func_001F11E0(&xf));
    self->xB0 = func_001F1290(&xf.r);
    if (self->x74 > 0 && !(self->x78 & 1)) {
        int n3 = 0;
        for (int i = 0; i < self->x74; i++) {
            Obj* o = self->x40[self->x64[i]];
            st = 0;
            o->v4(self->x84, &out, &st);
            if (chk(st, o)) {
                o->x34 = 0;
                o->x38 = st;
                o->x8 = (*o->x1C)->f;
                self->x78 = 8;
            }
            if (o->x78 == 3) n3++;
        }
        if (n3 >= self->x74) self->x78 = 8;
    }
    Obj* c = self->x40[self->x48];
    if (!(self->x20 & 1) && c) {
        f32 a = func_002600C0(self);
        if (!(a + self->x84 < func_00260100(self))) {
            st = 1;
            c->x34 = 0;
            c->x38 = 1;
            c->x8 = (*c->x1C)->f - 0.0083333338f;
        }
    }
    if (self->x8F == 1) c->x8 = self->x90;
    self->x2C->v7(self->x84);
    if (*(volatile s32*)&self->x44) self->x2C->v8(*func_005463E0(self->x30), self->x44);
    else self->x2C->v8(*func_005463E0(self->x30), 0);
    func_0025E3F0(self, 0.1f);
    if (self->x60 != c->x38) {
        self->x60 = c->x38;
        res |= 1;
    }
    return res;
}
/* NNhkMotionObject_vfunc04 was func_0025E0B0 (address 0x0025E0B0); evidence: analysis/naming/names.csv */
