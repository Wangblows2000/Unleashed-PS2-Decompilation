#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
class CVector_GAIA_2ND { public: f32 x, y, z; CVector_GAIA_2ND() { func_001F94C0(this); } CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_GAIA_2ND() {} };
extern "C" int func_00298870(int, int);
extern "C" void func_00298AB0(int, int);
extern "C" void func_001F97A0(V*, const CVector_GAIA_2ND*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
struct Sub { f32 a; f32 b; int id; int pad; CVector_GAIA_2ND v; };
struct O { char pad[0x9E0]; CVector_GAIA_2ND p; Sub s; char pad2[0xA80 - 0xA10]; u8 flag; char pad3[0x5A18 - 0xA81]; u32 mode; };
extern "C" void func_00988BD0(O*, int, int, int, f32);
inline void Play(int h, Sub* s, V* v, const CVector_GAIA_2ND* p) {
    CVector_GAIA_2ND up(0.0f, 1.0f, 0.0f);
    func_001F97A0(&v[0], p);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v);
    func_00298CE0(1.0471336841583252f, h, s->id, &v[2], &v[1], &v[0]);
}
extern "C" void CDarkGaiaSecondDamageCam_vfunc01_GAIA_2ND(void*, O* o) {
    V v[3];
    o->flag = 0;
    int h = D_00872CE8->h;
    Sub* s = &o->s;
    if (h) {
        if (s->id == -1) s->id = func_00298870(h, 3);
        if (s->id != -1) {
            func_00298AB0(h, 1);
            Play(h, s, v, &o->p);
        }
    }
    o->s.a = 5.0f;
    o->s.b = 0.0f;
    CVector_GAIA_2ND l1;
    CVector_GAIA_2ND l2;
    switch (o->mode) {
    case 0: func_00988BD0(o, 1, 0, 0, 0.2f); break;
    case 1: func_00988BD0(o, 0, 0, 0, 0.2f); break;
    case 2: func_00988BD0(o, 2, 0, 0, 0.2f); break;
    case 3: func_00988BD0(o, 4, 0, 0, 0.2f); break;
    case 4: func_00988BD0(o, 3, 0, 0, 0.2f); break;
    case 5: func_00988BD0(o, 5, 0, 0, 0.2f); break;
    case 6: func_00988BD0(o, 0, 0, 0, 0.2f); break;
    }
}
