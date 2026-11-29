#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F94C0(void* p);

class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    virtual ~C_008621F8() {}
};
struct O_00912B90 {
    u8 pad0[0xA8C];
    void* pA8C;
    u8 padA90[0xAF0 - 0xA90];
    C_008621F8 vAF0;
    u8 padB00[0xB10 - 0xB00];
    f32 fB10;
    f32 fB14;
    f32 fB18;
    u8 padB1C[0xB28 - 0xB1C];
    f32 fB28;
    u8 padB2C[0xB8C - 0xB2C];
    s32 iB8C;
    s32 iB90;
};
extern "C" f32 func_00238420(void* p);
extern "C" void func_00238560(void* p, f32 f, C_008621F8* v);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_00910FA0(O_00912B90* s, const C_008621F8& v);
extern "C" C_008621F8 func_001F93C0(const C_008621F8& v);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 k);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" void func_00912B90(O_00912B90* self) {
    if (!self->iB90) {
        if (!self->iB8C) return;
        if (fabsf(self->fB18 - self->fB28) < 2.0f) return;
        self->iB90 = 1;
    }
    C_008621F8 a;
    func_00238560(self->pA8C, func_00238420(self->pA8C) - self->fB18, &a);
    C_008621F8 v = func_00910FA0(self, func_008D0AE0(a, self->vAF0));
    v.y = 0.0f;
    func_008CF260(&v, func_008CF250(func_001F93C0(v), 10.0f));
    self->fB10 = v.x;
    self->fB18 = v.z;
}
