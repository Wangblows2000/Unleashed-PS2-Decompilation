#include "common.h"
extern "C" void* func_000D6BD0(u32);
struct CVector_LANCER;
extern "C" void func_001F94C0(CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() { func_001F94C0(this); }
    virtual ~CVector_LANCER() {}
};
class CO_00163E30_00992D80 {
public:
    CO_00163E30_00992D80();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CO_00163E30_00992D80();
};
class CStateMachine_BossEggLancer_CState : public CO_00163E30_00992D80 {
public:
    CStateMachine_BossEggLancer_CState() {}
    virtual ~CStateMachine_BossEggLancer_CState();
};
class BossEggLancer_CStateSpawn : public CStateMachine_BossEggLancer_CState {
public:
    char p0[0x80 - 0x4];
    CVector_LANCER m80;
    CVector_LANCER m90;
    char p1[0x10];
    CVector_LANCER mb0;
    CVector_LANCER mc0;
    CVector_LANCER md0;
    CVector_LANCER me0;
    char p2[0x10];
    CVector_LANCER m100;
    CVector_LANCER m110;
    char p3[0x130 - 0x120];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    BossEggLancer_CStateSpawn() {}
    virtual ~BossEggLancer_CStateSpawn();
};
class boost_detail_sp_counted_base_LANCER {
public:
    long use; long weak;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    boost_detail_sp_counted_base_LANCER() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base_LANCER();
};
class boost_detail_sp_counted_impl_p_BossEggLancer_CStateSpawn : public boost_detail_sp_counted_base_LANCER {
public:
    BossEggLancer_CStateSpawn* px;
    boost_detail_sp_counted_impl_p_BossEggLancer_CStateSpawn(BossEggLancer_CStateSpawn* p) : px(p) {}
    virtual ~boost_detail_sp_counted_impl_p_BossEggLancer_CStateSpawn();
};
class C_0086DFD0 { public: virtual ~C_0086DFD0() {} };
class std_bad_alloc_LANCER : public C_0086DFD0 { public: virtual ~std_bad_alloc_LANCER() {} };
extern "C" void func_000D15C0(const std_bad_alloc_LANCER&);
extern "C" void func_00993E30(boost_detail_sp_counted_base_LANCER**, BossEggLancer_CStateSpawn*, BossEggLancer_CStateSpawn*);
extern "C" u8 D_0086D810[];
extern "C" u8 D_0086DA90[];
extern "C" u8 D_0086DC28[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
static inline void initv(u8* q) { *(void**)(q + 0xC) = D_0086DC28; func_001F94C0((CVector_LANCER*)q); }
struct SP { BossEggLancer_CStateSpawn* px; boost_detail_sp_counted_base_LANCER* pn; };
extern "C" void func_00994D50(SP* s) {
    u8* r;
    if ((r = (u8*)func_000D6BD0(0x130)) != 0) {
        CStateMachineBase_CStateBase_Construct(r);
        *(void**)r = D_0086D810;
        *(void**)r = D_0086DA90;
        initv(r + 0x80);
        initv(r + 0x90);
        initv(r + 0xB0);
        initv(r + 0xC0);
        initv(r + 0xD0);
        initv(r + 0xE0);
        initv(r + 0x100);
        initv(r + 0x110);
    }
    BossEggLancer_CStateSpawn* p = (BossEggLancer_CStateSpawn*)r;
    s->px = p;
    s->pn = 0;
    boost_detail_sp_counted_base_LANCER* q = new boost_detail_sp_counted_impl_p_BossEggLancer_CStateSpawn(p);
    s->pn = q;
    if (q == 0) {
        delete p;
        func_000D15C0(std_bad_alloc_LANCER());
    }
    func_00993E30(&s->pn, p, p);
}
