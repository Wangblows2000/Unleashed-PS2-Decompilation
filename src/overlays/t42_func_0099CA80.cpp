#include "common.h"
struct CO_00990B00_00991A50 {
    char pad[12];
    CO_00990B00_00991A50(const char* n);
};
typedef void (*Mgr)(void*, void*, s32);
struct FVt { Mgr mgr; };
struct F {
    FVt* vt; u8 fn[0x1C];
    ~F() {
        if (vt) {
            if (vt->mgr) vt->mgr(fn, fn, 1);
            vt = 0;
        }
    }
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct ShP { void* px; SC pn; };
class S;
class Cm { public: virtual void v0(); virtual void v1(); virtual void v2(S*); };
class S { public: u8 p0[0xA88]; Cm uA88; u8 pA8C[0x10CC - 0xA8C]; s32 u10CC; };
extern "C" void func_00991A50(void*, s32);
extern "C" void func_00161CB0(Cm*, CO_00990B00_00991A50*, const F&);
extern "C" ShP func_001620C0(Cm*, CO_00990B00_00991A50*, f32);
extern "C" void func_00163B50(Cm*);
extern "C" void func_009862B0(S*, s32);
extern "C" F BossMoray_CStateSpawn_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateMove_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateAttack_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateDrop_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateFreeze_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateDamage_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" F BossMoray_CStateDie_MakeSharedPtr_MORAY_MakeFunction0_MORAY();
extern "C" const char* const D_009A5050[];
extern "C" const char* const D_009A5060[];
extern "C" const char* D_009A5070[];
extern "C" const char* D_009A5080[];
extern "C" const char* D_009A5090[];
extern "C" const char* D_009A50A0[];
extern "C" const char* D_009A50B0[];
#define REG(N, FN) { CO_00990B00_00991A50 a(N); func_00161CB0(&s->uA88, &a, FN()); func_00991A50(&a, -1); }
extern "C" void func_0099CA80(S* s) {
    s->uA88.v2(s);
    REG(D_009A5050[0], BossMoray_CStateSpawn_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A5060[0], BossMoray_CStateMove_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A5070[0], BossMoray_CStateAttack_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A5080[0], BossMoray_CStateDrop_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A5090[0], BossMoray_CStateFreeze_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A50A0[0], BossMoray_CStateDamage_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    REG(D_009A50B0[0], BossMoray_CStateDie_MakeSharedPtr_MORAY_MakeFunction0_MORAY)
    func_00163B50(&s->uA88);
    if (s->u10CC != 0) {
        CO_00990B00_00991A50 b(D_009A5060[0]);
        {
            ShP r = func_001620C0(&s->uA88, &b, 0.0f);
        }
        func_00991A50(&b, -1);
        func_009862B0(s, 0);
    } else {
        CO_00990B00_00991A50 c(D_009A5050[0]);
        {
            ShP r = func_001620C0(&s->uA88, &c, 0.0f);
        }
        func_00991A50(&c, -1);
    }
}
