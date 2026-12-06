#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0086F090 { public: f32 x, y, z;
    C_0086F090() { func_001F94C0(this); }
    C_0086F090(const C_0086F090& o) { func_001F9760(this, &o); }
    C_0086F090(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086F090() {} };
extern "C" void func_001F97A0(V*, const C_0086F090*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
extern "C" C_0086F090 func_009853F0(C_0086F090*, const C_0086F090&);
extern "C" C_0086F090 func_00997CB0(const void*, f32);
extern "C" void func_001F92E0(C_0086F090*, const C_0086F090&);
struct Sub { f32 a; f32 b; int id; int pad; C_0086F090 v10; C_0086F090 v20; char p30[0x20]; C_0086F090 v50; C_0086F090 v60; };
struct O { char pad[0x9F0]; Sub s; };
extern "C" s32 func_009859C0(O*);
extern "C" void func_0098A690(O*, C_0086F090*);
extern "C" void func_00996680(void*, Sub*, f32);
inline void Set(C_0086F090* d, const C_0086F090& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const C_0086F090& up) {
    func_001F97A0(&v[0], &s->v20);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(1.1868238f, h, s->id, &v[2], &v[1], &v[0]);
}
extern "C" void CSSonicFlyAttackCam_vfunc02_GAIA_2ND(char* self, O* o, f32 dt) {
    V v[3];
    Sub* s = &o->s;
    int h = D_00872CE8->h;
    if (h && s->id != -1 && !func_009859C0(o)) {
        C_0086F090 pos(s->v50);
        func_001F92E0(&pos, func_00997CB0(self + 0x10, dt / 60.0f));
        Set(&s->v50, pos);
        C_0086F090 d;
        func_0098A690(o, &d);
        Set(&s->v60, d);
        func_00996680(self, s, dt);
        Play(h, s, v, C_0086F090(0.0f, 1.0f, 0.0f));
    }
}
