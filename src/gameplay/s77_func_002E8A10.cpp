#include "common.h"
extern "C" void TMainTask_Construct(void* o);
extern "C" void func_00539F80(void* o, void* d, void* t);
extern "C" void* func_000E5540(void* o, int n);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_00885DE0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
static inline void* sobj() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_00885DE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0x11);
}
class CC_000E4520 { public: char pad0[4]; unsigned short flags; char pad[0x16]; virtual void v0() {} CC_000E4520(void* a); };
class CParticleState : public CC_000E4520 { public: int f20; int f24; CParticleState(void* a, int b) : CC_000E4520(a), f20(b) { flags |= 8; } virtual void v0() {} };
class CSonicEffectBrakeS : public CParticleState { public: s8 a; char pb[3]; int c; CSonicEffectBrakeS(int x); virtual void v0() {} };
CSonicEffectBrakeS::CSonicEffectBrakeS(int x) : CParticleState(sobj(), x), a(0), c(0) {}
