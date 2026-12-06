#include "common.h"
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgEnablePlayerPad_GAIA_2ND : CMessage_GAIA_2ND {
    u8 b;
    Message_MsgEnablePlayerPad_GAIA_2ND(u8 v) : b(v) {}
    virtual ~Message_MsgEnablePlayerPad_GAIA_2ND() {}
};
struct Message_MsgSSoSetRingConsume : CMessage_GAIA_2ND {
    u8 b;
    Message_MsgSSoSetRingConsume(u8 v) : b(v) {}
    virtual ~Message_MsgSSoSetRingConsume() {}
};
struct Message_MsgSSoSetAttackDisable : CMessage_GAIA_2ND {
    u8 b;
    Message_MsgSSoSetAttackDisable(u8 v) : b(v) {}
    virtual ~Message_MsgSSoSetAttackDisable() {}
};
struct Message_MsgSSoSetFlyAttackMode : CMessage_GAIA_2ND {
    u8 b;
    u8 c;
    Message_MsgSSoSetFlyAttackMode(u8 v, u8 w) : b(v), c(w) {}
    virtual ~Message_MsgSSoSetFlyAttackMode() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0098BEE0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12)
    virtual void v104(); virtual void v105(CMessage_GAIA_2ND*); virtual void v106(); virtual void v107();
    V8(13) V8(14) V8(15) V8(16) V8(17) V8(18) V8(19)
    virtual void v164(CMessage_GAIA_2ND*); virtual void v165(); virtual void v166();
    virtual void v167(CMessage_GAIA_2ND*); virtual void v168();
    virtual void v169(CMessage_GAIA_2ND*);
};
class UnkVirtO_0098BEE0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2)
    virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
};
class O : public UnkVirtO_0098BEE0 {
public:
    char p1[0x5A0C - 0x20];
    f32 f5A0C;
    char p2[0x5A18 - 0x5A10];
    s32 state;
};
struct T { char p0[0x5C]; O* o; s32 u60; s32 u64; };
extern "C" void* D_00872F48;
extern "C" O* func_00164070(T*);
extern "C" UnkVirt_0098BEE0* func_001ED790(void*, s32, s32);
extern "C" void BossDarkGaiaSecond_CStateNoDamage_vfunc04_GAIA_2ND(T* t) {
    t->o = func_00164070(t);
    t->u64 = -1;
    O* o = t->o;
    s32 anim;
    switch (o->state) {
    case 3: anim = 0x14; break;
    case 4: anim = 0x15; break;
    case 5: anim = 0x16; break;
    }
    o->v26(anim, 0, 0, 0.2f);
    t->o->f5A0C = 1.0f;
    Message_MsgEnablePlayerPad_GAIA_2ND a(0);
    func_001ED790(D_00872F48, 0, 0)->v105(&a);
    UnkVirt_0098BEE0* p = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoSetRingConsume b(0);
    p->v169(&b);
    Message_MsgSSoSetAttackDisable c(1);
    p->v164(&c);
    Message_MsgSSoSetFlyAttackMode d(0, 0);
    p->v167(&d);
}
