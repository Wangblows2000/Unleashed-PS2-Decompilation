#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F94C0(CVector_GAIA_2ND*);
extern "C" void func_001F9760(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {}
};
struct P16_00997300 { f32 x, y, z; };
struct M_00997300 { u8 b[0x40]; M_00997300() {} M_00997300(const M_00997300&); };
struct CMessage_GAIA_2ND {
    u32 unk0; u32 unk4; u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND { CVector_GAIA_2ND* p; C_0086EF58(CVector_GAIA_2ND* v) : p(v) {} virtual ~C_0086EF58() {} };
struct Message_MsgSSoGetAtkMtx : CMessage_GAIA_2ND { M_00997300 m; Message_MsgSSoGetAtkMtx() {} virtual ~Message_MsgSSoGetAtkMtx() {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00997300 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND*);
    V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17) V8(18)
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(); virtual void v158(CMessage_GAIA_2ND*);
};
struct R_00997300 { char p[0x100]; M_00997300 m; };
class Cam_00997300 {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4();
    virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8(); virtual void c9();
    virtual R_00997300* c10();
};
struct S_00997300 {
    f32 f0; s32 u4; s32 h8; s32 uC;
    CVector_GAIA_2ND v10;
    CVector_GAIA_2ND v20;
    char p30[0x90 - 0x30];
    u8 b90;
};
struct O_00997300 {
    char p0[0x9E0];
    CVector_GAIA_2ND v9E0;
    S_00997300 s;
    char pA84[0x1070 - 0xA84];
    CVector_GAIA_2ND v1070;
};
struct A_00997300 { char p[4]; u8 b4; };
struct G_00997300 { char p[0x6F8]; void* u6F8; };
extern "C" G_00997300* D_00872CE8;
extern "C" Cam_00997300* D_00872CAC;
extern "C" void* D_00872F48;
extern "C" UnkVirt_00997300* func_001ED790(void*, s32, s32);
extern "C" s32 func_00298870(void*, s32);
extern "C" void func_00298AB0(void*, s32);
extern "C" void func_00298CE0(void*, s32, P16_00997300*, P16_00997300*, P16_00997300*, f32);
extern "C" void func_001F97A0(P16_00997300*, const CVector_GAIA_2ND*);
extern "C" M_00997300 func_005182E0(const M_00997300&);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M_00997300*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
static inline void upd3D(void* d, S_00997300* s, const CVector_GAIA_2ND& a, const CVector_GAIA_2ND& up, const CVector_GAIA_2ND& c) {
    P16_00997300 pa, pu, pc;
    func_001F97A0(&pc, &c);
    func_001F97A0(&pu, &up);
    func_001F97A0(&pa, &a);
    func_00298CE0(d, s->h8, &pa, &pu, &pc, 1.0471337f);
}
static inline void start3D(S_00997300* s, const CVector_GAIA_2ND& c) {
    void* d = D_00872CE8->u6F8;
    if (d) {
        if (s->h8 == -1) s->h8 = func_00298870(d, 3);
        if (s->h8 != -1) {
            func_00298AB0(d, 1);
            CVector_GAIA_2ND up(0.0f, 1.0f, 0.0f);
            upd3D(d, s, s->v10, up, c);
        }
    }
}
static inline void setv(S_00997300* s, const CVector_GAIA_2ND& a, const CVector_GAIA_2ND& b) {
    func_009853F0(s->v10, a);
    func_009853F0(s->v20, b);
}
extern "C" void CSSonicFlyAtkStartCam_vfunc01_GAIA_2ND(A_00997300* a, O_00997300* o) {
    o->s.b90 = 0;
    S_00997300* s = &o->s;
    start3D(s, o->v9E0);
    o->s.f0 = 5.0f;
    o->s.u4 = 0;
    S_00997300* s2 = &o->s;
    CVector_GAIA_2ND pos;
    C_0086EF58 q(&pos);
    func_001ED790(D_00872F48, 0, 0)->v63(&q);
    pos.y += 0.6f;
    M_00997300 m = func_005182E0(D_00872CAC->c10()->m);
    CVector_GAIA_2ND w(pos);
    func_001F94E0(&w, &m);
    a->b4 = w.x > 0.0f;
    UnkVirt_00997300* g = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoGetAtkMtx m2;
    g->v158(&m2);
    CVector_GAIA_2ND u(o->v1070);
    if (a->b4) u.x *= -1.0f;
    func_001F94E0(&u, &m2.m);
    func_001F92E0(&u, &pos);
    setv(s2, u, pos);
    s2->b90 = 0;
    void* d = D_00872CE8->u6F8;
    if (d && s2->h8 != -1) {
        CVector_GAIA_2ND up(0.0f, 1.0f, 0.0f);
        upd3D(d, s2, s2->v10, up, s2->v20);
    }
}
