#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
extern "C" void* D_00872F48;
struct V { f32 x, y, z, w; };
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0086F090 {
public:
    f32 x, y, z;
    C_0086F090() { func_001F94C0(this); }
    C_0086F090(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0086F090(const C_0086F090& o) { func_001F9760(this, &o); }
    virtual ~C_0086F090() {}
};
struct C_0086EFB8 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_0086EFB8() { unk0 = 0; }
    virtual ~C_0086EFB8() {}
};
struct C_0086EF58 : C_0086EFB8 {
    C_0086F090* p;
    C_0086EF58(C_0086F090* v) : p(v) {}
    virtual ~C_0086EF58() {}
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_00987F40 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(C_0086EFB8* q);
};
class UnkVirt_00996D30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual u8* v10();
};
extern "C" UnkVirt_00996D30* D_00872CAC;
struct M40 { u8 b[0x40]; };
extern "C" const M40 D_007C2DE0;
extern "C" UnkVirt_00987F40* func_001ED790(void*, s32, s32);
extern "C" void func_001F97A0(V*, const C_0086F090*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
extern "C" C_0086F090 func_009853F0(C_0086F090*, const C_0086F090&);
extern "C" void func_001F92F0(C_0086F090*, const C_0086F090&);
extern "C" void func_001F92E0(C_0086F090*, const C_0086F090&);
extern "C" void Vec3_Normalize(C_0086F090*);
extern "C" void func_001F94D0(C_0086F090*, f32);
extern "C" f32 func_001F9300(const C_0086F090&, const C_0086F090&);
extern "C" void func_005182E0(M40*, const void*);
extern "C" void func_001FA490(M40*, const void*);
extern "C" void func_001F94E0(C_0086F090*, const M40&);
extern "C" void func_001F9F50(M40*, s32);
extern "C" f32 func_0067B488(f32);
struct Sub { f32 a; f32 b; int id; int pad; C_0086F090 v10; C_0086F090 v20; char p30[0x40]; C_0086F090 v70; C_0086F090 v80; u8 b90; };
struct O { char pad[0x9E0]; C_0086F090 p; Sub s; char pad2[0x104C - 0xA84]; f32 f104C; f32 f1050; f32 f1054; f32 f1058; f32 f105C; };
inline void Set(C_0086F090* d, const C_0086F090& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const C_0086F090* p, const C_0086F090& up) {
    func_001F97A0(&v[0], p);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(1.0471336841583252f, h, s->id, &v[2], &v[1], &v[0]);
}
extern "C" void CSSonicFlyCam_vfunc02_GAIA_2ND(void*, O* o) {
    V v[3];
    Sub* s = &o->s;
    bool moved;
    C_0086F090 p;
    C_0086EF58 q(&p);
    func_001ED790(D_00872F48, 0, 0)->v63(&q);
    C_0086F090* cur = &s->v10;
    C_0086F090 a(p);
    C_0086F090 b(*cur);
    func_001F92F0(&a, o->p);
    func_001F92F0(&b, o->p);
    C_0086F090 c(a);
    C_0086F090 d(b);
    c.y = 0.0f;
    d.y = 0.0f;
    Vec3_Normalize(&c);
    Vec3_Normalize(&d);
    f32 dot = func_001F9300(d, c);
    M40 m;
    func_005182E0(&m, D_00872CAC->v10() + 0x100);
    func_009853F0(&a, p);
    func_001F94E0(&a, m);
    f32 ang = 0.0f;
    if (dot < o->f1054) {
        ang = func_0067B488(o->f1054);
        if (a.x > 0.0f) ang = ang * -1.0f;
    }
    moved = false;
    if (ang != 0.0f) {
        C_0086F090 e(p);
        func_001F92F0(&e, o->p);
        e.y = 0.0f;
        C_0086F090 f(e);
        Vec3_Normalize(&f);
        func_001F94D0(&f, o->f104C);
        func_001F92E0(&e, f);
        M40 m2;
        func_001FA490(&m2, &D_007C2DE0);
        func_001F9F50(&m2, (s32)(10430.378f * ang));
        func_001F94E0(&e, m2);
        e.y = cur->y;
        func_001F92E0(&e, o->p);
        Set(&s->v10, e);
        moved = true;
    }
    f32 dy = p.y - cur->y;
    if (dy > o->f1058) {
        f32 k = dy - o->f1058;
        moved = true;
        C_0086F090 h(s->v10);
        h.y += k;
        Set(&s->v10, h);
        func_009853F0(&h, s->v20);
        h.y += k;
        Set(&s->v20, h);
    } else if (dy < o->f105C) {
        f32 k = dy - o->f105C;
        moved = true;
        C_0086F090 h(s->v10);
        h.y += k;
        Set(&s->v10, h);
        func_009853F0(&h, s->v20);
        h.y += k;
        Set(&s->v20, h);
    }
    s->b90 = moved;
    if (moved) {
        Set(&s->v70, s->v10);
        Set(&s->v80, s->v20);
        int hh = D_00872CE8->h;
        if (hh && s->id != -1) Play(hh, s, v, &s->v20, C_0086F090(0.0f, 1.0f, 0.0f));
    }
}
