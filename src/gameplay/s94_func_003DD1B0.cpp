#include "common.h"
struct S94W { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); virtual void v4(); virtual void v5(); };
struct S94X { char pad[0x24]; s32 f24; char pad2[4]; s32 f2C; };
extern "C" {
void func_000E1670(void* p);
void TMainTask_Construct(void* p);
void func_000D0230(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0(); void TMainTask_Destruct(); void func_000D02D0();
}
extern u8 D_00874C40[]; extern u8 D_00877120[]; extern u8 D_00874500[];
extern u8 D_008913A0[]; extern u8 D_008913B0[]; extern u8 D_008913C0[];
extern void* D_00872CC0; extern S94W* D_00872CD8; extern S94X* D_00872C08;
extern s8 D_00872C34; extern s8 D_00872C48; extern s8 D_00872C04;
extern f32 D_008709A8;
#define ACC_C() if (!D_00872CC0) { if (!D_00872C34) { func_000E1670(D_00874C40); func_00539F80(D_00874C40, (void*)func_000E16E0, D_008913B0); D_00872C34 = 1; } D_00872CC0 = D_00874C40; }
#define ACC_W() if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0); D_00872C48 = 1; } D_00872CD8 = (S94W*)D_00877120; }
#define ACC_X() if (!D_00872C08) { if (!D_00872C04) { func_000D0230(D_00874500); func_00539F80(D_00874500, (void*)func_000D02D0, D_008913C0); D_00872C04 = 1; } D_00872C08 = (S94X*)D_00874500; }
extern "C" { void* func_000E5540(void* w, s32 n); }
extern u8 D_00891480[];
static inline void* w94() {
    if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891480); D_00872C48 = 1; } D_00872CD8 = (S94W*)D_00877120; }
    return func_000E5540(D_00872CD8, 0x11);
}
class CC_000E4520 { public: char pad[4]; u16 flags; char pad2[0x16]; virtual void v0() {} CC_000E4520(void* a); };
class CParticleState : public CC_000E4520 {
public:
    s32 f20;
    CParticleState(void* v, s32 a) : CC_000E4520(v) { f20 = a; flags |= 8; }
    virtual void v0() {}
};
class CSonicEffectWalk : public CParticleState {
public:
    char padx[4]; u8 f28; u8 f29;
    CSonicEffectWalk(s32 a);
    virtual void v0() {}
};
CSonicEffectWalk::CSonicEffectWalk(s32 a) : CParticleState(w94(), a) {
    f28 = 0;
    f29 = 0;
}
/* CSonicEffectWalk_Construct was func_003DD1B0 (address 0x003DD1B0); evidence: analysis/naming/names.csv */
