#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class CD_008CFB60 { public: virtual ~CD_008CFB60(); char pad[0x54]; };
class CStateMachine_EnmThunderBall : public CD_008CFB60 { public: virtual ~CStateMachine_EnmThunderBall() {} };
struct CD_00388DD0 { char b[0x10]; ~CD_00388DD0(); };
class UnkRef0_008E7E70 { public: virtual ~UnkRef0_008E7E70(); };
class UnkRef_008E7E70 : public UnkRef0_008E7E70 { public: u16 u4; s16 u6; };
class UnkM_008E7E70 { public: virtual void a0(); virtual void a1(); char pad[0x150 - 4]; };
extern "C" void func_008D4320(void* p);
struct T48G { s8 f; s32 n; };
extern T48G D_00873FF8;
extern "C" u8 D_00948670[];
struct SeMgr { u8 on; u8 pad[3]; void* p4; };
extern "C" SeMgr* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948690[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_002C5000(void* p, s32 id, s32 a, s32 b);
class UnkX_008E7E70 {
public:
    char pad[0x1C];
    virtual ~UnkX_008E7E70();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_008E7E70 { public: char pad[0x28]; virtual void w0(); };
class CD_EnemyOpt : public UnkX_008E7E70, public UnkB2_008E7E70 {
public:
    virtual ~CD_EnemyOpt();
};
class EnmThunderBall;
extern "C" void func_00278190(EnmThunderBall* p);
inline SeMgr* GetSe() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, func_002C2570, D_00948690);
            D_00873F94 = 1;
        }
        D_00873264 = (SeMgr*)D_009481A0;
    }
    return D_00873264;
}
class EnmThunderBall : public CD_EnemyOpt {
public:
    char p0[0x5A0 - 0x4C];
    UnkM_008E7E70 m5a0;
    UnkM_008E7E70 m6f0;
    UnkM_008E7E70 m840;
    u8 u990;
    char p1[0x9F0 - 0x991];
    UnkRef_008E7E70* p9f0;
    UnkRef_008E7E70* p9f4;
    CStateMachine_EnmThunderBall m9f8;
    CVector_ENM_DAY ma50;
    CVector_ENM_DAY ma60;
    char p2[0xA7C - 0xA70];
    s32 ua7c;
    CD_00388DD0 ma80;
    virtual ~EnmThunderBall();
};
EnmThunderBall::~EnmThunderBall() {
    s32 id = ua7c;
    if (id != -1) {
        SeMgr* m = GetSe();
        if (m && m->on && m->p4) {
            func_002C5000(m->p4, id, -1, -1);
        }
        ua7c = -1;
    }
    UnkRef_008E7E70* r = p9f0;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        p9f0 = 0;
    }
    r = p9f4;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        p9f4 = 0;
    }
    func_00278190(this);
    UnkM_008E7E70* m = &m5a0;
    m->a1();
    m = &m6f0;
    m->a1();
    m = &m840;
    m->a1();
    if (u990) {
        if (D_00873FF8.n > 0) {
            if (--D_00873FF8.n == 0) {
                func_008D4320(D_00948670);
                D_00873FF8.f = 0;
            }
            u990 = 0;
        }
    }
}
