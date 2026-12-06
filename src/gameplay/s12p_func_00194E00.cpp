/*
 * func_00194E00 -- SLUS_218.46. Names are placeholders.
 * Calls func_001952D0, then pushes `new CC_000F3E00(global, functor)` 7+1 times onto the list object at
 * D_00880150 (List_InsertPtr = insert at end()), then sets D_00872E54 = 1. Same shape as v10_func_00497BB0.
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
extern "C" List D_00880150;
extern "C" u8 D_00872E54;
extern "C" void func_001952D0();
extern "C" void* D_00870C64;
extern "C" Fn CPlayerSpeedPostureInput3DStandard_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C68;
extern "C" Fn CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C6C;
extern "C" Fn CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C70;
extern "C" Fn CSonicPostureInput3DKeepRunning_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C74;
extern "C" Fn CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C78;
extern "C" Fn CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00870C7C;
extern "C" Fn CSonicPostureInputForwardAutoRun_MakeSharedPtr_MakeFunction0();
extern "C" void func_00194E00() {
    func_001952D0();
    D_00880150.push_back(new CC_000F3E00(D_00870C64, CPlayerSpeedPostureInput3DStandard_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C68, CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C6C, CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C70, CSonicPostureInput3DKeepRunning_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C74, CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C78, CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(D_00870C7C, CSonicPostureInputForwardAutoRun_MakeSharedPtr_MakeFunction0()));
    D_00880150.push_back(new CC_000F3E00(0, Fn()));
    D_00872E54 = 1;
}
