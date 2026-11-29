#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct H3951E0 {
    u8 hit;
    char pad[0xF];
    C_0084A2C0 up;
    C_0084A2C0 n;
    char tail[0x10];
    H3951E0() : hit(0), up(0.0f, 1.0f, 0.0f), n(0.0f, 0.0f, 0.0f) {}
};
struct S3951E0 { char pad[4]; u16 h4; char pad2[0xC0 - 6]; C_0084A2C0 vC0; char pad3[0x200 - 0xD0]; C_0084A2C0 v200; };
extern "C" C_0084A2C0 func_001F7E60();
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001F9D00(const C_0084A2C0* v);
extern "C" void* func_00109970(void* s, s32 i);
extern "C" void* func_00109540(void* s, s32 i);
extern "C" void func_001F92E0(C_0084A2C0* d, const C_0084A2C0& v);
extern "C" void func_00212DD0(void* p, C_0084A2C0* v);
extern "C" void func_002119A0(void* p, C_0084A2C0* v);
extern "C" void func_0020F470(void* p, f32 f);
extern "C" C_0084A2C0 func_00212E20(void* p);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_00211A00(void* p, H3951E0* h, C_0084A2C0* v, s32 n, f32 f);
extern "C" void func_00395730(S3951E0* s);
extern "C" s32 func_00395460(S3951E0* s);
extern "C" void func_001F9D70(C_0084A2C0* d, C_0084A2C0* s);
extern "C" void func_001FE260(void* p, void* s);
extern "C" void func_003951E0(S3951E0* self, f32 dt) {
    C_0084A2C0 e = func_0016F6D0(dt, func_001F7E60());
    C_0084A2C0 d = func_001F9D00(&self->vC0);
    C_0084A2C0 c(self->v200);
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
