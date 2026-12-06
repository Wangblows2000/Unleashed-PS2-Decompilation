#include "common.h"
extern "C" void TMainTask_Construct(void* o);
extern "C" void func_00539F80(void* o, void* d, void* t);
extern "C" void* func_000E5540(void* o, int n);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_00885E00[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void CVector_Construct47(void*, void*);
static inline void* sobj() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_00885E00);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0x11);
}
class CC_000E4520 { public: char pad0[4]; unsigned short flags; char pad[0x16]; virtual void v0() {} CC_000E4520(void* a); };
class CParticleState : public CC_000E4520 { public: int f20; int f24; CParticleState(void* a, int b) : CC_000E4520(a), f20(b) { flags |= 8; } virtual void v0() {} };
class CSonicEffectDrift : public CParticleState { public: s8 a; char pb[3]; int c, d, e, f; CSonicEffectDrift(int x); virtual void v0() {} };
CSonicEffectDrift::CSonicEffectDrift(int x) : CParticleState(sobj(), x), a(0), c(0), d(0), e(0), f(0) { CVector_Construct47((char*)this + 0x40, this); }
/* CSonicEffectDrift_Construct was func_002E8DC0 (address 0x002E8DC0); evidence: analysis/naming/names.csv */
