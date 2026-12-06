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
struct Message_MsgSSoGetAtkTgtStartPos : C_0086EFB8 {
    C_0086F090 v;
    Message_MsgSSoGetAtkTgtStartPos() {}
    virtual ~Message_MsgSSoGetAtkTgtStartPos() {}
};
struct Message_MsgSSoGetAttackSpeed : C_0086EFB8 {
    f32 f;
    Message_MsgSSoGetAttackSpeed() {}
    virtual ~Message_MsgSSoGetAttackSpeed() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00997900 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17) V8(18)
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(Message_MsgSSoGetAttackSpeed* q);
    virtual void v157(); virtual void v158();
    virtual void v159(Message_MsgSSoGetAtkTgtStartPos* q);
};
extern "C" UnkVirt_00997900* func_001ED790(void*, s32, s32);
extern "C" int func_00298870(int, int);
extern "C" void func_00298AB0(int, int);
extern "C" void func_001F97A0(V*, const C_0086F090*);
extern "C" void func_00298CE0(f32, int, int, V*, V*, V*);
extern "C" C_0086F090 func_009853F0(C_0086F090*, const C_0086F090&);
extern "C" void func_0098A670(void*);
extern "C" void func_0098A690(void*, C_0086F090*);
extern "C" C_0086F090 func_009866C0(C_0086F090*, const C_0086F090&);
extern "C" void Vec3_Normalize(C_0086F090*);
extern "C" C_0086F090 func_00997CB0(C_0086F090*, f32);
extern "C" void func_001F92F0(C_0086F090*, const C_0086F090&);
extern "C" void func_001F94D0(C_0086F090*, f32);
extern "C" void func_00985A40(void*, s32);
struct Sub { f32 a; f32 b; int id; int pad; C_0086F090 v10; C_0086F090 v20; C_0086F090 v30; C_0086F090 v40; C_0086F090 v50; };
struct O { char pad[0x9E0]; C_0086F090 p; Sub s; char pad2[0xA80 - 0xA50]; u8 flag; char pad3[0x1060 - 0xA81]; f32 f1060; };
struct P { char pad[0x10]; C_0086F090 v10; };
inline void Set(C_0086F090* d, const C_0086F090& v) { func_009853F0(d, v); }
inline void Play(int h, Sub* s, V* v, const C_0086F090* p) {
    C_0086F090 up(0.0f, 1.0f, 0.0f);
    func_001F97A0(&v[0], p);
    func_001F97A0(&v[1], &up);
    func_001F97A0(&v[2], &s->v10);
    func_00298CE0(1.0471336841583252f, h, s->id, &v[2], &v[1], &v[0]);
}
extern "C" void CSSonicFlyAttackCam_vfunc01_GAIA_2ND(P* t, O* o) {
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
    Sub* s2 = &o->s;
    func_0098A670(o);
    Set(&s2->v30, s2->v10);
    Set(&s2->v40, s2->v20);
    s2->a = 10.0f;
    s2->b = 0.0f;
    UnkVirt_00997900* g = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoGetAtkTgtStartPos q;
    g->v159(&q);
    C_0086F090 w;
    func_0098A690(o, &w);
    C_0086F090 c(q.v);
    func_009853F0(&t->v10, func_009866C0(&w, c));
    Vec3_Normalize(&t->v10);
    func_001F92F0(&c, func_00997CB0(&t->v10, o->f1060));
    Set(&s2->v50, c);
    Message_MsgSSoGetAttackSpeed r;
    g->v156(&r);
    func_001F94D0(&t->v10, r.f);
    func_00985A40(o, 0);
}
