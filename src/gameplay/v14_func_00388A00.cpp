#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001FA490(void* d, const void* s);
struct M {
    char b[0x40];
    M(const M& o) { func_001FA490(this, &o); }
    M& operator=(const M& o) { func_001FA490(this, &o); return *this; }
};
struct E {
    s32 f0;
    char pad4[0xC];
    char m10[0x10];
    char m20[0x10];
    f32 f30;
    f32 f34;
    s32 f38;
    char pad3C[4];
    char m40[0x10];
    char m50[0x10];
};
struct K { f32 f0; char pad4[0xC]; E e; char pad[0x90 - 0x70]; };
struct Self {
    char pad0[0x10];
    V m10;
    V m20;
    V m30;
    s32 pad40;
    K* f44;
    char pad48[8];
    M m50;
};
extern "C" {
V func_001FA590(const M&, const V&);
V func_0016F6D0(f32, const void*);
V func_000ED300(const V&, const V&);
V func_000ED2F0(const V&, const V&);
V func_000DB420(const V&, const V&);
M func_001FA500(const M&, const M&);
V func_001FA620(const M&, const V&);
void func_001F9F50(M*, s32);
void func_001F9EC0(M*, s32);
void func_001F9FE0(M*, s32);
}
extern M D_007C2DE0;
extern "C" void func_00388A00(Self* self, s32 idx, f32 t) {
    K* k = &self->f44[idx];
    f32 b = t / k->f0;
    E* e = &k->e;
    M m200(self->m50);
    V v1F0 = func_001FA590(m200, V(0.0f, 0.0f, 0.0f));
    f32 a = 1.0f - b;
    V v1E0 = func_000ED300(func_0016F6D0(a, e->m10), func_0016F6D0(b, e->m20));
    M m1A0(D_007C2DE0);
    func_001F9F50(&m1A0, (s32)(182.04445f * v1E0.y));
    func_001F9EC0(&m1A0, (s32)(182.04445f * v1E0.x));
    func_001F9FE0(&m1A0, (s32)(182.04445f * v1E0.z));
    if (e->f0 == 2) m1A0 = func_001FA500(m200, m1A0);
    f32 h = e->f30 * a + e->f34 * b;
    V v190 = func_000ED300(func_0016F6D0(a, e->m40), func_0016F6D0(b, e->m50));
    if (e->f38 == 1) func_000DB420(v190, func_000ED300(v190, v1F0));
    if (e->f38 == 2) func_000DB420(v190, func_001FA590(m200, v190));
    func_000DB420(self->m30, v190);
    V v180 = func_000ED2F0(v190, func_001FA620(m1A0, V(0.0f, 0.0f, h)));
    func_000DB420(self->m10, v180);
    V v170 = func_001FA620(m1A0, V(0.0f, 1.0f, 0.0f));
    func_000DB420(self->m20, v170);
}
