#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
    virtual ~C_008621F8() {}
};
struct O_009110E0 {
    u8 pad0[0x520];
    C_008621F8 v520;
    u8 pad530[0xA8C - 0x530];
    void* pA8C;
    u8 padA90[0xAF0 - 0xA90];
    C_008621F8 vAF0;
    C_008621F8 vB00;
    u8 vB10_[0x8];
    f32 fB18;
    u8 vB1C[4];
    C_008621F8 vB20;
    u8 padB30[0x10];
    C_008621F8 vB40;
    C_008621F8 vB50;
    u8 padB60[0x10];
    C_008621F8 vB70;
    u8 padB80[0xB94 - 0xB80];
    s32 iB94;
    u8 padB98[0xBB0 - 0xB98];
    s32 iBB0;
    s8 bBB4;
};
extern "C" {
C_008621F8 func_00911040(O_009110E0* self, C_008621F8 v);
C_008621F8 func_00910FA0(O_009110E0* self, C_008621F8 v);
f32 func_00238420(void* p);
void func_00238480(void* p, C_008621F8* v);
void func_00238560(void* p, f32 t, C_008621F8* v);
C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
void Vec3_Normalize(C_008621F8* v);
f32 func_001F9300(const C_008621F8* a, const C_008621F8* b);
C_008621F8 func_001F93C0(const C_008621F8* a);
C_008621F8 func_008CF250(const C_008621F8& a, f32 f);
void func_00912DD0(O_009110E0* self, s32 a);
void func_00911540(O_009110E0* self);
}
extern "C" f32 fabsf(f32);
#define fabsf_ fabsf
extern "C" void func_009110E0(O_009110E0* self) {
    C_008621F8 a = func_00911040(self, self->vB20);
    C_008621F8 b = func_00910FA0(self, self->vB50);
    if (self->iB94 == 0) {
        C_008621F8 p;
        C_008621F8 q;
        C_008621F8 d;
        f32 t = func_00238420(self->pA8C) - self->fB18;
        func_00238480(self->pA8C, &p);
        func_00238560(self->pA8C, t, &q);
        if (self->fB18 <= 0.0f) {
            func_008CF260(&d, func_008D0AE0(q, p));
        } else {
            func_008CF260(&d, func_008D0AE0(p, q));
        }
        d.y = 0.0f;
        Vec3_Normalize(&d);
        {
            f32 e = d.x - self->vB00.x;
            if (fabsf_(e) <= 0.02f) self->vB00.x = d.x;
            else self->vB00.x = self->vB00.x + 0.5f * e;
        }
        {
            f32 e = d.y - self->vB00.y;
            if (fabsf_(e) <= 0.02f) self->vB00.y = d.y;
            else self->vB00.y = self->vB00.y + 0.5f * e;
        }
        {
            f32 e = d.z - self->vB00.z;
            if (fabsf_(e) <= 0.02f) self->vB00.z = d.z;
            else self->vB00.z = self->vB00.z + 0.5f * e;
        }
        Vec3_Normalize(&self->vB00);
    }
    C_008621F8 c = func_00911040(self, self->vB20);
    func_008CF260(&self->vB70, func_008D0AE0(c, a));
    self->vB70.y = 0.0f;
    func_008CF260(&self->vB50, func_00911040(self, b));
    C_008621F8 e = func_008D0AE0(func_008D0870(func_00911040(self, *(C_008621F8*)self->vB10_), self->vAF0), self->vB70);
    if (self->iBB0) {
        func_001F94C0(&self->vB40);
        func_001F94C0(&self->vB50);
        func_001F94C0(&self->vB70);
        if (--self->bBB4 <= 0) func_00912DD0(self, 0);
    } else {
        func_008CF260(&self->vB40, func_008D0AE0(e, self->v520));
        if (self->iB94) {
            f32 len = func_001F9300(&self->vB00, &self->vB40);
            func_008CF260(&self->vB40, func_008CF250(func_001F93C0(&self->vB00), len));
        }
        func_00911540(self);
    }
}
