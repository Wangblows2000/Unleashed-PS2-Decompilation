#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
struct Quat { f32 x, y, z, w; Quat() {} Quat& operator=(const Quat& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct Mtx { f32 m[16]; };
struct S {
    u8 b;
    char pad[0xF];
    Vec up;
    Vec v;
    s32 i;
    S() : b(0), up(0.0f, 1.0f, 0.0f), v(0.0f, 0.0f, 0.0f) {}
};
struct Obj { char pad[4]; u16 h4; char pad2[0xC0 - 6]; char mC0[0x140]; Vec v200; };
extern "C" Vec func_001F7E60();
extern "C" Vec func_0016F6D0(const Vec& v, f32 f);
extern "C" Vec func_001F9D00(void* p);
extern "C" Quat func_001F8B90(void* p);
extern "C" void* func_00109970(void* p, s32 i);
extern "C" void func_001F92E0(Vec& a, const Vec& b);
extern "C" void func_00212DD0(void* p, Vec* v);
extern "C" void func_00211690(void* p, Quat* v);
extern "C" void func_002119A0(void* p, Vec* v);
extern "C" void func_0020F470(void* p, f32 f);
extern "C" Vec func_00212E20(void* p);
extern "C" Vec func_000DB420(Vec& d, const Vec& s);
extern "C" Quat func_00211970(void* p);
extern "C" void func_00211A00(void* p, S* s, Vec* v, s32 n, f32 f);
extern "C" Quat func_001F8BE0(const Vec& a, const Vec& b);
extern "C" void func_001F8830(Quat& a, const Quat& b);
extern "C" void func_00395730(Obj* p);
extern "C" Mtx func_001FA1B0(const Quat& q);
extern "C" void func_001F9D70(void* p, const Vec& v);
extern "C" void* func_00109540(Obj* p, s32 i);
extern "C" void func_001FE260(void* a, void* b);
extern "C" s32 func_00395460(Obj* p);
extern "C" void func_00394F30(Obj* self, f32 f) {
    Vec v160 = func_0016F6D0(func_001F7E60(), f);
    Vec v150 = func_001F9D00(self->mC0);
    Quat q = func_001F8B90(self->mC0);
    Vec v130(self->v200);
    S s;
    void* o = func_00109970(self, 0);
    func_001F92E0(v130, v160);
    func_00212DD0(o, &v150);
    func_00211690(o, &q);
    func_002119A0(o, &v130);
    func_0020F470(o, f);
    func_000DB420(v150, func_00212E20(o));
    q = func_00211970(o);
    func_00211A00(o, &s, &v130, 1, f);
    if (s.b) {
        func_001F8830(q, func_001F8BE0(Vec(0.0f, 1.0f, 0.0f), s.up));
        if (s.i == 1) {
            func_00395730(self);
            self->h4 |= 1;
            return;
        }
    }
    func_000DB420(self->v200, v130);
    func_001FA1B0(q);
    func_001F9D70(self->mC0, v150);
    func_001FE260(func_00109540(self, 0), self->mC0);
    if (func_00395460(self)) {
        func_00395730(self);
        self->h4 |= 1;
        return;
    }
}
