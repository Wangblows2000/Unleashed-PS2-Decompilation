#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
extern "C" void* D_00872F48;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
class C_0086F090 { public: f32 x, y, z; C_0086F090() { func_001F94C0(this); } C_0086F090(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0086F090() {} };
struct C_0086EFB8 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_0086EFB8() { unk0 = 0; }
    virtual ~C_0086EFB8() {}
};
struct C_0086EF58 : C_0086EFB8 {
    C_0086F090* p;
    C_0086EF58(C_0086F090* q) : p(q) {}
    virtual ~C_0086EF58() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_009976A0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(C_0086EFB8* q);
};
extern "C" UnkVirt_009976A0* func_001ED790(void*, s32, s32);
extern "C" C_0086F090 func_009853F0(C_0086F090*, const C_0086F090&);
extern "C" void func_001F97A0(V*, const C_0086F090*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
struct Sub { f32 a; f32 b; int id; int pad; C_0086F090 v10; C_0086F090 v20; };
inline void Play(int h, Sub* s, V* v, const C_0086F090& dir) {
    func_009853F0(&s->v20, dir);
    C_0086F090 up(0.0f, 1.0f, 0.0f);
    func_001F97A0(&v[0], &s->v20);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(1.0471336841583252f, h, s->id, &v[2], &v[1], &v[0]);
}
struct O { char pad[0x9F0]; Sub s; };
extern "C" void CSSonicFlyAtkStartCam_vfunc02_GAIA_2ND(void*, O* o) {
    V v[3];
    UnkVirt_009976A0* g;
    int h = D_00872CE8->h;
    Sub* s = &o->s;
    if (h && s->id != -1) {
        g = func_001ED790(D_00872F48, 0, 0);
        C_0086F090 dir;
        C_0086EF58 q(&dir);
        g->v63(&q);
        dir.y += 0.6f;
        Play(h, s, v, dir);
    }
}
