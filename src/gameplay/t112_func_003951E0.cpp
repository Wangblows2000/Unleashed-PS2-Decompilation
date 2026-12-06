#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct H3951E0 {
    u8 hit;
    char pad[0xF];
    CVector up;
    CVector n;
    char tail[0x10];
    H3951E0() : hit(0), up(0.0f, 1.0f, 0.0f), n(0.0f, 0.0f, 0.0f) {}
};
struct S3951E0 { char pad[4]; u16 h4; char pad2[0xC0 - 6]; CVector vC0; char pad3[0x200 - 0xD0]; CVector v200; };
extern "C" CVector func_001F7E60();
extern "C" CVector func_0016F6D0(f32 f, const CVector& v);
extern "C" CVector func_001F9D00(const CVector* v);
extern "C" void* func_00109970(void* s, s32 i);
extern "C" void* func_00109540(void* s, s32 i);
extern "C" void func_001F92E0(CVector* d, const CVector& v);
extern "C" void func_00212DD0(void* p, CVector* v);
extern "C" void func_002119A0(void* p, CVector* v);
extern "C" void func_0020F470(void* p, f32 f);
extern "C" CVector func_00212E20(void* p);
extern "C" CVector func_000DB420(const CVector& a, const CVector& b);
extern "C" void func_00211A00(void* p, H3951E0* h, CVector* v, s32 n, f32 f);
extern "C" void func_00395730(S3951E0* s);
extern "C" s32 func_00395460(S3951E0* s);
extern "C" void func_001F9D70(CVector* d, CVector* s);
extern "C" void func_001FE260(void* p, void* s);
extern "C" void func_003951E0(S3951E0* self, f32 dt) {
    CVector e = func_0016F6D0(dt, func_001F7E60());
    CVector d = func_001F9D00(&self->vC0);
    CVector c(self->v200);
    H3951E0 h;
    void* m = func_00109970(self, 0);
    func_001F92E0(&c, e);
    func_00212DD0(m, &d);
    func_002119A0(m, &c);
    func_0020F470(m, dt);
    func_000DB420(d, func_00212E20(m));
    func_00211A00(m, &h, &c, 1, dt);
    if (h.hit) {
        func_00395730(self);
        self->h4 |= 1;
        return;
    }
    func_000DB420(self->v200, c);
    func_001F9D70(&self->vC0, &d);
    func_001FE260(func_00109540(self, 0), &self->vC0);
    if (func_00395460(self)) {
        func_00395730(self);
        self->h4 |= 1;
        return;
    }
}
