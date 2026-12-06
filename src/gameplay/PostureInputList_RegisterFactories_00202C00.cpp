/*
 * PostureInputList_RegisterFactories -- SLUS_218.46. Names are placeholders.
 * Calls func_002030D0, then pushes `new CC_000F3E00(global, functor)` 7+1 times onto the list object at
 * D_00880C80 (List_InsertPtr = insert at end()), then sets D_00873028 = 1. Same shape as v10_func_00497BB0.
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
extern "C" List D_00880C80;
extern "C" u8 D_00873028;
extern "C" void func_002030D0();
extern "C" void* D_00871220;
extern "C" Fn CPlayerSpeedPostureInput2DStandard_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00871224;
extern "C" Fn CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00871228;
extern "C" Fn CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0();
extern "C" void* D_0087122C;
extern "C" Fn CSonicPostureInput2DKeepRunning_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00871230;
extern "C" Fn CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00871234;
extern "C" Fn CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0();
extern "C" void* D_00871238;
extern "C" Fn CPlayerSpeedPostureInput2DStandard_MakeSharedPtr_MakeFunction0();
extern "C" void PostureInputList_RegisterFactories() {
    func_002030D0();
    D_00880C80.push_back(new CC_000F3E00(D_00871220, CPlayerSpeedPostureInput2DStandard_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_00871224, CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_00871228, CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_0087122C, CSonicPostureInput2DKeepRunning_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_00871230, CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_00871234, CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(D_00871238, CPlayerSpeedPostureInput2DStandard_MakeSharedPtr_MakeFunction0()));
    D_00880C80.push_back(new CC_000F3E00(0, Fn()));
    D_00873028 = 1;
}
/* PostureInputList_RegisterFactories was func_00202C00 (address 0x00202C00); evidence: analysis/naming/names.csv */
