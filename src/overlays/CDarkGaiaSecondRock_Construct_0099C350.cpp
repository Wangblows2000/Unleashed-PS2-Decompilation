#include "common.h"
struct CVector_GAIA_2ND;
extern "C" void func_001F94C0(CVector_GAIA_2ND*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    virtual ~CVector_GAIA_2ND() {}
};
struct UnkA_0099C350 {
    char pad[0x1C];
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
struct UnkB_0099C350 { char pad[0x28]; virtual void b0(); };
struct X370_0099C350 { virtual void x0(); virtual void x1(); virtual void x2(s32); };
struct CC_Enemy_2 : public UnkA_0099C350, public UnkB_0099C350 {
    char p4C[0x370 - 0x4C];
    X370_0099C350 m370;
    char p374[0x4B0 - 0x374];
    u8 m4B0[0x510 - 0x4B0];
    f32 f510, f514, f518;
    char p51C[0x520 - 0x51C];
    u8 v520[0x590 - 0x520];
    CC_Enemy_2(s32, f32, f32);
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void CMessageManager_Construct(void* obj);
extern "C" void CMessageManager_Destruct(void* obj, s32 flags);
extern "C" void func_00109F00(void*, s32, void*);
extern void* D_00872D88;
extern s8 D_00874454;
extern u8 D_009A0030[];
extern u8 D_009A0380[];
static inline void* Mgr2() {
    if (!D_00872D88) {
        if (!D_00874454) {
            CMessageManager_Construct(D_009A0030);
            __register_global_object(D_009A0030, (void*)CMessageManager_Destruct, D_009A0380);
            D_00874454 = 1;
        }
        D_00872D88 = D_009A0030;
    }
    return D_00872D88;
}
struct M_0099C350 { u8 b[0x40]; };
struct V4_0099C350 { f32 x, y, z, w; V4_0099C350(const V4_0099C350& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct CMessage_GAIA_2ND {
    u32 unk0; u32 unk4; u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgSSoGetAtkMoveMtx : CMessage_GAIA_2ND { M_0099C350 m; Message_MsgSSoGetAtkMoveMtx() {} virtual ~Message_MsgSSoGetAtkMoveMtx() {} };
struct Message_MsgSSoGetAtkTgtStartPos : CMessage_GAIA_2ND { CVector_GAIA_2ND v; Message_MsgSSoGetAtkTgtStartPos() {} virtual ~Message_MsgSSoGetAtkTgtStartPos() {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0099C350 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17) V8(18)
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(CMessage_GAIA_2ND*); virtual void v158(); virtual void v159(CMessage_GAIA_2ND*);
};
struct N_0099C350 { char p[0x14]; s32 u14; };
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
struct P_0099C350 {
    s32 u0; f32 f4; char p8[8];
    CVector_GAIA_2ND v10, v20, v30;
    f32 f40;
    P_0099C350& operator=(const P_0099C350& o) {
        u0 = o.u0; f4 = o.f4;
        func_009853F0(v10, o.v10);
        func_009853F0(v20, o.v20);
        func_009853F0(v30, o.v30);
        f40 = o.f40;
        return *this;
    }
};
extern "C" void* D_00872F48;
extern "C" char D_007C2DD0[];
extern "C" void* func_001F7C90(s32, s32);
extern "C" N_0099C350* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" UnkVirt_0099C350* func_001ED790(void*, s32, s32);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M_0099C350*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_001FA490(M_0099C350*, const M_0099C350*);
extern "C" void func_001F9D70(M_0099C350*, const void*);
extern "C" V4_0099C350 func_001F8B90(const M_0099C350&);
extern "C" void func_00278BB0(void*, V4_0099C350*);
extern "C" void func_00279180(void*);
class CDarkGaiaSecondRock : public CC_Enemy_2 {
public:
    u8 b590; u8 p591[3];
    s32 u594;
    char p598[8];
    P_0099C350 s;
    char p5E4[0x5F0 - 0x5E4];
    s32 u5F0;
    CDarkGaiaSecondRock(s32 a, const P_0099C350& p);
};
CDarkGaiaSecondRock::CDarkGaiaSecondRock(s32 a, const P_0099C350& p) : CC_Enemy_2(0, 0.0f, 0.0f), b590(0), u594(a), u5F0(0) {
    func_00109F00(Mgr2(), 1, (UnkB_0099C350*)this);
    void* n = func_001F7C90(1, 0x2C);
    m370.x2(func_000FDA10(func_000FDA10(n, 0), 0)->u14);
    func_000DA520(m4B0, &m370, func_000FDA10(n, 1));
    s = p;
    UnkVirt_0099C350* g = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoGetAtkMoveMtx m1;
    g->v157(&m1);
    Message_MsgSSoGetAtkTgtStartPos m2;
    g->v159(&m2);
    s.v10.z *= -1.0f;
    func_001F94E0(&s.v10, &m1.m);
    func_001F92E0(&s.v10, &m2.v);
    s.v30.z *= -1.0f;
    func_001F94E0(&s.v30, &m1.m);
    M_0099C350 q;
    func_001FA490(&q, &m1.m);
    func_001F9D70(&q, D_007C2DD0);
    V4_0099C350 r = func_001F8B90(q);
    func_00278BB0(this, &r);
    func_009853F0(*(CVector_GAIA_2ND*)v520, s.v10);
    f32 sc = s.f4;
    f510 = sc; f514 = sc; f518 = sc;
    func_00279180(this);
}
