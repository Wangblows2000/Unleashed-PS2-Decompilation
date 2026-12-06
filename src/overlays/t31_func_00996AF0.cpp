#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
extern "C" void* D_00872F48;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
class CVector_GAIA_2ND { public: f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {} };
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND {
    CVector_GAIA_2ND* p;
    C_0086EF58(CVector_GAIA_2ND* q) : p(q) {}
    virtual ~C_0086EF58() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00996AF0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND* q);
};
extern "C" UnkVirt_00996AF0* func_001ED790(void*, s32, s32);
extern "C" int func_00298870(int, int);
extern "C" void func_00298AB0(int, int);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F97A0(V*, const CVector_GAIA_2ND*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void Vec3_Normalize(CVector_GAIA_2ND*);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
struct Sub { f32 a; f32 b; int id; int pad; CVector_GAIA_2ND v10; CVector_GAIA_2ND v20; char p30[0x40]; CVector_GAIA_2ND v70; CVector_GAIA_2ND v80; u8 flag; };
struct O { char pad[0x9E0]; CVector_GAIA_2ND p; Sub s; char pad2[0x104C - 0xA84]; f32 x104C; f32 x1050; };
inline void Set(CVector_GAIA_2ND* d, const CVector_GAIA_2ND& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const CVector_GAIA_2ND& up) {
    func_001F97A0(&v[0], &s->v20);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(1.0471336841583252f, h, s->id, &v[2], &v[1], &v[0]);
}
extern "C" void CSSonicFlyCam_vfunc01_GAIA_2ND(void*, O* o) {
    V v[3];
    Sub* s = &o->s;
    int h = D_00872CE8->h;
    if (h) {
        if (s->id == -1) s->id = func_00298870(h, 3);
        if (s->id != -1) {
            CVector_GAIA_2ND dir;
            C_0086EF58 q(&dir);
            func_001ED790(D_00872F48, 0, 0)->v63(&q);
            f32 y = o->x1050;
            CVector_GAIA_2ND a(dir.x, y, dir.z);
            func_001F92F0(&a, CVector_GAIA_2ND(o->p.x, y, o->p.z));
            Vec3_Normalize(&a);
            func_001F94D0(&a, o->x104C);
            func_001F92E0(&a, dir);
            a.y = o->x1050;
            Set(&s->v10, a);
            Set(&s->v20, o->p);
            s->flag = 0;
            Set(&s->v70, a);
            Set(&s->v80, o->p);
            func_00298AB0(h, 1);
            Play(h, s, v, CVector_GAIA_2ND(0.0f, 1.0f, 0.0f));
        }
    }
}
