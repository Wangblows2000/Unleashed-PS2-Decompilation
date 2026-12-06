#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector_GAIA_2ND { public: f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {} };
extern "C" void func_001F97A0(V*, const CVector_GAIA_2ND*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" CVector_GAIA_2ND func_00997CB0(const void*, f32);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
struct Sub { f32 a; f32 b; int id; int pad; CVector_GAIA_2ND v10; CVector_GAIA_2ND v20; char p30[0x20]; CVector_GAIA_2ND v50; CVector_GAIA_2ND v60; };
struct O { char pad[0x9F0]; Sub s; };
extern "C" s32 func_009859C0(O*);
extern "C" void func_0098A690(O*, CVector_GAIA_2ND*);
extern "C" void func_00996680(void*, Sub*, f32);
inline void Set(CVector_GAIA_2ND* d, const CVector_GAIA_2ND& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const CVector_GAIA_2ND& up) {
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
        CVector_GAIA_2ND pos(s->v50);
        func_001F92E0(&pos, func_00997CB0(self + 0x10, dt / 60.0f));
        Set(&s->v50, pos);
        CVector_GAIA_2ND d;
        func_0098A690(o, &d);
        Set(&s->v60, d);
        func_00996680(self, s, dt);
        Play(h, s, v, CVector_GAIA_2ND(0.0f, 1.0f, 0.0f));
    }
}
