#include "common.h"
struct M { f32 m[16]; M(const M& o); };
extern "C" void func_001FA490(M* d, const void* s);
extern "C" M func_001FA500(const void* a, const void* b);
struct C;
extern "C" void func_0023B040(C* c, s32 i, M* m);
struct C {
    char pad[0x360];
    M m360;
    M m3A0;
    char pad3E0[0x420 - 0x3E0];
    s32 f420;
    char pad424[0x458 - 0x424];
    s32 f458[4];
    s32 f468[4];
    void setv(int i, s32 a, s32 b) { f458[i] = a; f468[i] = b; }
    void update() {
        if (f420 >= 0) {
            M t = func_001FA500(&m360, &m3A0);
            func_0023B040(this, f420, &t);
        }
    }
    void setA(const void* m) { func_001FA490(&m360, m); update(); }
    void setB(const void* m) { func_001FA490(&m3A0, m); update(); }
};
struct S {
    char pad[0x54];
    f32 f54;
    f32 f58;
    C* c;
    char pad60[0x1CC - 0x60];
    char p1CC[0x200 - 0x1CC];
    M m200;
    M m240;
    M m280;
    char pad2C0[8];
    s32 f2C8[4];
    char pad2D8[4];
    s32 f2DC[4];
};
extern "C" void* func_000D6BD0(u32 n);
extern "C" C* CSonicBossLaser_Construct(C* c, s32 a, f32 x, f32 y);
extern "C" char D_007667D0[];
extern "C" void func_000D2990(void* a, void* b, s32 c, void* d, s32 e);
inline C* make(S* s) {
    C* c = (C*)func_000D6BD0(0x490);
    if (c) c = CSonicBossLaser_Construct(c, 0, s->f54, s->f58);
    return c;
}
extern "C" void CSonicBossBattery_vfunc02(S* s) {
    s->c = make(s);
    s->c->setA(&s->m200);
    s->c->setB(&func_001FA500(&s->m240, &s->m280));
    s->c->setv(0, s->f2C8[0], s->f2DC[0]);
    s->c->setv(1, s->f2C8[1], s->f2DC[1]);
    s->c->setv(2, s->f2C8[2], s->f2DC[2]);
    s->c->setv(3, s->f2C8[3], s->f2DC[3]);
    func_000D2990(s->p1CC, s, 2, D_007667D0, 0x010003E8);
}
/* CSonicBossBattery_vfunc02 was func_0048BFE0 (address 0x0048BFE0); evidence: analysis/naming/names.csv */
