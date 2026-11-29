#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 CV;
struct Mtx { f32 m[16]; };
extern "C" void func_001FA490(void*, const void*);
struct M { char b[0x40]; M(const void* o) { func_001FA490(this, o); } M(const M& o) { func_001FA490(this, &o); }
           M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
extern "C" Mtx D_007C2DE0;
extern "C" CV func_001FA590(const M&, const CV&);
extern "C" CV func_001FA620(const M&, const CV&);
extern "C" M func_001FA500(const M&, const M&);
extern "C" CV func_0016F6D0(f32, const void*);
extern "C" CV func_000ED300(const CV&, const CV&);
extern "C" CV func_000DB420(void*, const CV&);
extern "C" void func_001F9F50(M*, int);
extern "C" void func_001F9EC0(M*, int);
extern "C" void func_001F9FE0(M*, int);
struct K { s32 kind; char p0[0xC]; char v10[0x10]; char v20[0x10]; s32 x30; char p1[0xC]; char v40[0x10]; char v50[0x10]; };
struct E { f32 len; char p[0xC]; K k; char p2[0x90 - 0x70]; };
struct S { char p0[0x10]; char v10[0x10]; char v20[0x10]; char v30[0x10]; char p1[4]; E* x44; char p2[8]; char m50[0x40]; };
extern "C" void func_003886D0(S* self, int idx, f32 t)
{
    E* e = &self->x44[idx];
    K* k = &e->k;
    f32 u = t / e->len;
    M m(self->m50);
    CV a = func_001FA590(m, CV(0.0f, 0.0f, 0.0f));
    f32 w = 1.0f - u;
    CV b = func_000ED300(func_0016F6D0(w, k->v10), func_0016F6D0(u, k->v20));
    if (k->kind == 1) func_000DB420(&b, func_000ED300(b, a));
    if (k->kind == 2) func_000DB420(&b, func_001FA590(m, b));
    func_000DB420(self->v10, b);
    CV c = func_000ED300(func_0016F6D0(w, k->v40), func_0016F6D0(u, k->v50));
    M m2(&D_007C2DE0);
    func_001F9F50(&m2, (int)(182.04444885253906f * c.y));
    func_001F9EC0(&m2, (int)(182.04444885253906f * c.x));
    func_001F9FE0(&m2, (int)(182.04444885253906f * c.z));
    if (k->x30 == 2) m2 = func_001FA500(m, m2);
    CV d = func_001FA620(m2, CV(0.0f, 1.0f, 0.0f));
    func_000DB420(self->v20, d);
    CV f = func_000ED300(b, func_001FA620(m2, CV(0.0f, 0.0f, 1.0f)));
    func_000DB420(self->v30, f);
}
