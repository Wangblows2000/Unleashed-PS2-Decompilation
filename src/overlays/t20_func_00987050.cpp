#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {}
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgSSoSetCenterPos : CMessage_GAIA_2ND {
    CVector_GAIA_2ND v;
    Message_MsgSSoSetCenterPos(const CVector_GAIA_2ND& a) : v(a) {}
    virtual ~Message_MsgSSoSetCenterPos() {}
};
struct Message_MsgSSoSetMoveRadius : CMessage_GAIA_2ND {
    f32 f;
    Message_MsgSSoSetMoveRadius(f32 a) : f(a) {}
    virtual ~Message_MsgSSoSetMoveRadius() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00987050 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15)
    V8(16) V8(17) V8(18) V8(19)
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165();
    virtual void v166(CMessage_GAIA_2ND* q);
    virtual void v167();
    virtual void v168(CMessage_GAIA_2ND* q);
};
struct T { u8 p0[0x20]; u8 u20[0x9E0 - 0x20]; CVector_GAIA_2ND u9E0; u8 p1[0x1084 - 0x9F0]; f32 u1084; u8 p2[0x109C - 0x1088]; u8 u109C[4]; };
extern "C" void* D_00872F48;
extern "C" char D_0099D980[];
extern "C" SP func_00992490(void*);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" UnkVirt_00987050* func_001ED790(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" CVector_GAIA_2ND func_009853F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void func_004C9820(CVector_GAIA_2ND*);
extern "C" void func_00987050(T* s) {
    {
        SP sp = func_00992490(s->u109C);
        InvokeTargetByIdWithFileLine(s->u20, D_0099D980, 0x531, func_001ED750(D_00872F48, 0, 0), sp);
    }
    CVector_GAIA_2ND v(0.0f, 0.0f, -s->u1084);
    func_009853F0(&s->u9E0, v);
    UnkVirt_00987050* o = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoSetCenterPos a(s->u9E0);
    o->v166(&a);
    Message_MsgSSoSetMoveRadius b(s->u1084);
    o->v168(&b);
    func_004C9820(&s->u9E0);
}
