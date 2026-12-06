#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector_GAIA_2ND { public: f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {} };
struct M { u8 b[0x40]; };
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
struct Message_MsgSSoGetAtkMoveMtx : CMessage_GAIA_2ND {
    M m;
    Message_MsgSSoGetAtkMoveMtx() {}
    virtual ~Message_MsgSSoGetAtkMoveMtx() {}
};
struct Message_MsgSSoSetRockHitData : CMessage_GAIA_2ND {
    CVector_GAIA_2ND v;
    Message_MsgSSoSetRockHitData(const CVector_GAIA_2ND& a) : v(a) {}
    virtual ~Message_MsgSSoSetRockHitData() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0099CC00 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND* q);
    V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17) V8(18)
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(CMessage_GAIA_2ND* q);
    virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(CMessage_GAIA_2ND* q);
};
extern "C" void* D_00872F48;
extern "C" const char* D_00872BA0;
extern "C" char D_0099FCB8[];
extern "C" UnkVirt_0099CC00* func_001ED790(void*, s32, s32);
extern "C" void* func_0016B850(void*);
extern "C" s32 func_009941A0(void*, const char*);
extern "C" s32 func_009859C0(void*);
extern "C" void func_00985870(void*);
extern "C" CVector_GAIA_2ND func_001F9D00(const void*);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_001F9E20(M*, const M*);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M*);
extern "C" void Vec3_Normalize(CVector_GAIA_2ND*);
struct S { char p0[4]; u16 x4; char p6[0x4D0 - 6]; u8 mtx[0x40]; char p510[0x594 - 0x510]; void* x594; };
struct P { char p0[0x1C]; char name[1]; };
extern "C" s32 func_0099CC00(S* s, P* p) {
    if (s->x4 & 1) return 0;
    if (!func_009941A0(p->name, D_0099FCB8)) return 0;
    UnkVirt_0099CC00* g = func_001ED790(D_00872F48, 0, 0);
    if (func_009941A0(func_0016B850(g), D_00872BA0)) return 0;
    if (func_009859C0(s->x594)) return 0;
    CVector_GAIA_2ND d;
    C_0086EF58 q(&d);
    g->v63(&q);
    CVector_GAIA_2ND t = func_001F9D00(s->mtx);
    func_001F92F0(&d, t);
    g = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoGetAtkMoveMtx o;
    g->v157(&o);
    M m2;
    func_001F9E20(&m2, &o.m);
    func_001F94E0(&d, &m2);
    d.z = 0.0f;
    if (d.x == 0.0f && d.y == 0.0f) d.x = 1.0f;
    Vec3_Normalize(&d);
    d.z = -0.5f;
    Vec3_Normalize(&d);
    func_001F94E0(&d, &o.m);
    Vec3_Normalize(&d);
    Message_MsgSSoSetRockHitData o2(d);
    g->v170(&o2);
    func_00985870(s->x594);
    return 1;
}
