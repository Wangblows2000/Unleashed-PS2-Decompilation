#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F9760(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_00517E30(void*, const void*);
struct CVector_GAIA_2ND {
    f32 x; f32 y; f32 z;
    CVector_GAIA_2ND(const void* s) { func_00517E30(this, s); }
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {}
};
struct V4_0098C990 { f32 x; f32 y; f32 z; f32 w; V4_0098C990(const V4_0098C990& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct Q_0098C990 { u8 b[0x40]; };
struct CMessage_GAIA_2ND {
    u32 unk0; u32 unk4; u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgEnablePlayerPad_GAIA_2ND : CMessage_GAIA_2ND { u8 b; Message_MsgEnablePlayerPad_GAIA_2ND(u8 v) : b(v) {} virtual ~Message_MsgEnablePlayerPad_GAIA_2ND() {} };
struct Message_MsgSSoSetRingConsume : CMessage_GAIA_2ND { u8 b; Message_MsgSSoSetRingConsume(u8 v) : b(v) {} virtual ~Message_MsgSSoSetRingConsume() {} };
struct Message_MsgSSoSetAttackDisable : CMessage_GAIA_2ND { u8 b; Message_MsgSSoSetAttackDisable(u8 v) : b(v) {} virtual ~Message_MsgSSoSetAttackDisable() {} };
struct Message_MsgSSoSetFlyAttackMode : CMessage_GAIA_2ND { u8 b; u8 c; Message_MsgSSoSetFlyAttackMode(u8 v, u8 w) : b(v), c(w) {} virtual ~Message_MsgSSoSetFlyAttackMode() {} };
struct Message_MsgSetRotation_GAIA_2ND : CMessage_GAIA_2ND { V4_0098C990 v; Message_MsgSetRotation_GAIA_2ND(const V4_0098C990& o) : v(o) {} virtual ~Message_MsgSetRotation_GAIA_2ND() {} };
struct Message_MsgSetPosition_GAIA_2ND : CMessage_GAIA_2ND { CVector_GAIA_2ND v; Message_MsgSetPosition_GAIA_2ND(const CVector_GAIA_2ND& o) : v(o) {} virtual ~Message_MsgSetPosition_GAIA_2ND() {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0098C990 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7)
    virtual void v64(CMessage_GAIA_2ND*); virtual void v65(); virtual void v66();
    virtual void v67(CMessage_GAIA_2ND*);
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    V8(9) V8(10) V8(11) V8(12)
    virtual void v104(); virtual void v105(CMessage_GAIA_2ND*); virtual void v106(); virtual void v107();
    V8(13) V8(14) V8(15) V8(16) V8(17) V8(18) V8(19)
    virtual void v164(CMessage_GAIA_2ND*); virtual void v165(); virtual void v166();
    virtual void v167(CMessage_GAIA_2ND*); virtual void v168();
    virtual void v169(CMessage_GAIA_2ND*);
};
class UnkVirtO_0098C990 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2)
    virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
};
class O : public UnkVirtO_0098C990 {
public:
    char p0[0x520 - 0x20];
    u8 vec520[0x10];
    char p1[0x59E0 - 0x530];
    f32 f59E0;
    char p2[0x5A00 - 0x59E4];
    s32 u5A00;
    char p3[0x5A0C - 0x5A04];
    f32 f5A0C;
};
struct T { char p0[0x5C]; O* o; s32 u60; u8 b64; };
extern "C" void* D_00872F48;
extern u8 D_007C2DE0[];
extern u8 D_0099D1F0[];
extern "C" O* func_00164070(T*);
extern "C" UnkVirt_0098C990* func_001ED790(void*, s32, s32);
extern "C" void func_001FA490(Q_0098C990*, const void*);
extern "C" void func_001F9F50(Q_0098C990*, s32);
extern "C" V4_0098C990 func_001F8B90(const Q_0098C990&);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const Q_0098C990*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const void*);
extern "C" void BossDarkGaiaSecond_CStateDie_vfunc04_GAIA_2ND(T* t) {
    t->o = func_00164070(t);
    t->u60 = -1;
    t->o->u5A00 = 0;
    t->o->v26(0x17, 0, 0, 0.2f);
    t->o->f5A0C = 1.0f;
    Message_MsgEnablePlayerPad_GAIA_2ND a(0);
    func_001ED790(D_00872F48, 0, 0)->v105(&a);
    UnkVirt_0098C990* p = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoSetRingConsume b(0);
    p->v169(&b);
    Message_MsgSSoSetAttackDisable c(1);
    p->v164(&c);
    Message_MsgSSoSetFlyAttackMode d(0, 1);
    p->v167(&d);
    Q_0098C990 q;
    func_001FA490(&q, D_007C2DE0);
    f32 ang = 180.0f + t->o->f59E0;
    if (!(ang < 360.0f)) ang -= 360.0f;
    func_001F9F50(&q, (s32)(182.04443359375f * ang));
    V4_0098C990 r = func_001F8B90(q);
    Message_MsgSetRotation_GAIA_2ND e(r);
    p->v67(&e);
    CVector_GAIA_2ND v(D_0099D1F0);
    {
        func_001FA490(&q, D_007C2DE0);
        func_001F9F50(&q, (s32)(182.04443359375f * t->o->f59E0));
        func_001F94E0(&v, &q);
    }
    func_001F92E0(&v, t->o->vec520);
    Message_MsgSetPosition_GAIA_2ND f(v);
    p->v64(&f);
    t->b64 = 0;
}
