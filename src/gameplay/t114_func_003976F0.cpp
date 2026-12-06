#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* d);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct Q { f32 x, y, z, w; };
struct S {
    char pad0[0x1A8];
    f32 f1A8;
    f32 f1AC;
    char pad1b0[0x40];
    char m1F0[0x84];
    f32 f274;
};
extern "C" {
void* func_00109970(S*, s32);
void* func_00109540(S*, s32);
CVector func_001F9D00(const void*);
CVector func_000DB420(CVector&, const CVector&);
Q func_001F8B90(const void*);
CVector func_001F9CF0(const void*);
CVector func_001F93C0(const CVector&);
CVector func_0016F6D0(const CVector&, f32);
void func_00212DD0(void*, CVector*);
void func_00211690(void*, Q*);
void func_002119A0(void*, CVector*);
void func_0020F470(void*, f32);
CVector func_00212E20(void*);
void func_001F9D70(void*, CVector*);
void func_001FE260(void*, void*);
void func_00398020(S*);
void func_00398170(S*);
void GimSonicRocketSideF_SendTakeOnVelocity(S*);
s32 func_00397910(S*);
void func_00397D90(S*);
void func_00397B80(S*);
}
extern "C" void func_003976F0(S* self, f32 dt) {
    void* s1 = func_00109970(self, 0);
    void* s0 = func_00109540(self, 0);
    Q q;
    CVector a;
    CVector b;
    self->f274 = self->f274 + self->f1A8 * dt;
    if (self->f274 >= self->f1AC) self->f274 = self->f1AC;
    func_000DB420(a, func_001F9D00(self->m1F0));
    q = func_001F8B90(self->m1F0);
    func_000DB420(b, func_0016F6D0(func_001F93C0(func_001F9CF0(self->m1F0)), self->f274));
    func_00212DD0(s1, &a);
    func_00211690(s1, &q);
    func_002119A0(s1, &b);
    func_0020F470(s1, dt);
    func_000DB420(a, func_00212E20(s1));
    func_001F9D70(self->m1F0, &a);
    func_001FE260(s0, self->m1F0);
    func_00398020(self);
    func_00398170(self);
    GimSonicRocketSideF_SendTakeOnVelocity(self);
    if (func_00397910(self)) {
        func_00397D90(self);
        func_00397B80(self);
    }
}
