/*
 * func_00497BB0 -- SLUS_218.46, 0x00497BB0, 4032 bytes. Names are placeholders.
 * Calls func_00498B70, then 27 times pushes `new CC_000F3E00(global, functor)` onto the list object at
 * D_00898230 (List_InsertPtr = insert at end(), end sentinel at D_00898234), then sets D_00873878 = 1.
 * The functor temporary looks like a boost::function (vtable pointer + buffer, clear() on destruction).
 * TENTATIVE: all types and meanings.
 */
#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct FnVt { void (*manager)(void* in, void* out, int op); };
struct Fn {
    FnVt* vt;
    char buf[0x18];
    Fn() : vt(0) {}
    ~Fn() {
        if (vt) {
            if (vt->manager) vt->manager(buf, buf, 1);
            vt = 0;
        }
    }
};
class CC_000F3E00 { public: char pad[0x18]; CC_000F3E00(void* g, const Fn& f); };
struct It {
    void* n;
    It(void* p) : n(p) {}
    It(const It& o) : n(o.n) {}
};
struct List;
extern "C" It List_InsertPtr(List* l, It pos, void* const& x);
struct List {
    void* head;
    char end_[8];
    void push_back(void* const& x) { List_InsertPtr(this, It(end_), x); }
};
extern "C" List D_00898230;
extern "C" u8 D_00873878;
extern "C" void func_00498B70();
extern "C" void* D_00872618;
extern "C" Fn CSSonicPosture3DStandard_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087261C;
extern "C" Fn CPlayerSpeedPosture3DAir_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872620;
extern "C" Fn CPlayerSpeedPosture3DVerticalAir_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872624;
extern "C" Fn TPostureBrake_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872628;
extern "C" Fn TPostureStop_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872640;
extern "C" Fn CSonicPosture3DSliding_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872644;
extern "C" Fn CSonicPostureGrind_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872648;
extern "C" Fn CSonicPostureDrift_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087262C;
extern "C" Fn CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872630;
extern "C" Fn CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087264C;
extern "C" Fn TPostureLightSpeedDash_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872650;
extern "C" Fn CSonicPostureQuickStepPath_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872654;
extern "C" Fn CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872658;
extern "C" Fn CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872634;
extern "C" Fn TPostureShoesSliding_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087265C;
extern "C" Fn TPostureWallJumpReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872660;
extern "C" Fn TPostureWallWalkReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872638;
extern "C" Fn TPostureExternalTakeObject_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872664;
extern "C" Fn CSonicPosture3DBobsleigh_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872668;
extern "C" Fn CSonicPostureForwardAutoRun_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087266C;
extern "C" Fn CSonicPostureForwardAutoRunConst_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087263C;
extern "C" Fn CPlayerSpeedPostureStop3D_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872670;
extern "C" Fn CSSonicPosture3DFly_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872674;
extern "C" Fn CSSonicPosture3DFlyAttack_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00872678;
extern "C" Fn CSSonicPosture3DFlyAtkStart_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087267C;
extern "C" Fn CSSonicPosture3DFlyDead_MakeSharedPtr_MakeFunction0();
extern "C" void func_00497BB0() {
    func_00498B70();
    D_00898230.push_back(new CC_000F3E00(D_00872618, CSSonicPosture3DStandard_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087261C, CPlayerSpeedPosture3DAir_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872620, CPlayerSpeedPosture3DVerticalAir_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872624, TPostureBrake_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872628, TPostureStop_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872640, CSonicPosture3DSliding_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872644, CSonicPostureGrind_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872648, CSonicPostureDrift_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087262C, CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872630, CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087264C, TPostureLightSpeedDash_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872650, CSonicPostureQuickStepPath_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872654, CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872658, CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872634, TPostureShoesSliding_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087265C, TPostureWallJumpReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872660, TPostureWallWalkReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872638, TPostureExternalTakeObject_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872664, CSonicPosture3DBobsleigh_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872668, CSonicPostureForwardAutoRun_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087266C, CSonicPostureForwardAutoRunConst_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087263C, CPlayerSpeedPostureStop3D_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872670, CSSonicPosture3DFly_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872674, CSSonicPosture3DFlyAttack_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_00872678, CSSonicPosture3DFlyAtkStart_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(D_0087267C, CSSonicPosture3DFlyDead_MakeSharedPtr_MakeFunction0()));
    D_00898230.push_back(new CC_000F3E00(0, Fn()));
    D_00873878 = 1;
}
