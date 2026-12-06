#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
extern "C" const char* D_0099F210[];
extern "C" const char* D_0099F230[];
struct V { f32 x, y, z, w; };
class CVector_GAIA_2ND { public: f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {} };
extern "C" void func_001F97A0(V*, const CVector_GAIA_2ND*);
extern "C" void func_00298CE0(int, int, V*, V*, V*, f32);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" CVector_GAIA_2ND func_001F9D00(const void*);
extern "C" void func_001FA490(void*, const void*);
struct M { u8 b[0x40]; M() {} M(const void* o) { func_001FA490(this, o); } };
class Anim { public: virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5();
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(f32); };
extern "C" void func_0039CCF0(Anim*, const char*, M*, M*);
struct Sub { f32 a; f32 b; int id; int pad; CVector_GAIA_2ND v10; CVector_GAIA_2ND v20; };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class O {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2)
    virtual void* v24();
    char p20[0x9F0 - 0x20]; Sub s; char pA20[0x5A40 - 0xA20]; Anim anim;
};
inline void Set(CVector_GAIA_2ND* d, const CVector_GAIA_2ND& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const CVector_GAIA_2ND& up, f32 k) {
    func_001F97A0(&v[0], &s->v20);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(h, s->id, &v[2], &v[1], &v[0], k);
}
extern "C" void func_00996800(void*, O* o, f32 dt, f32 k) {
    V v[3];
    Sub* s = &o->s;
    int h = D_00872CE8->h;
    if (h && s->id != -1) {
        M m2;
        M m1(o->v24());
        o->anim.a11(dt / 2.0f);
        func_0039CCF0(&o->anim, D_0099F210[0], &m2, &m1);
        Set(&s->v10, func_001F9D00(&m2));
        func_0039CCF0(&o->anim, D_0099F230[0], &m2, &m1);
        Set(&s->v20, func_001F9D00(&m2));
        Play(h, s, v, CVector_GAIA_2ND(0.0f, 1.0f, 0.0f), k);
    }
}
