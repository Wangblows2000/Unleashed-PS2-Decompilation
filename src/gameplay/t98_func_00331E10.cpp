#include "common.h"
class UnkVirt_00331E10 {
public:
    s64 use_count_;
    s64 weak_count_;
    virtual ~UnkVirt_00331E10();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
    void release() { if (--use_count_ == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_00331E10* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->add_ref_copy(); }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP { void* px; SC pn; SP(const SP& o) : px(o.px), pn(o.pn) {} };
struct W19B { u32 d[4]; };
struct Sg { char pad[0x28]; s32 x28; bool is19() { return x28 == 0x19; } };
extern Sg D_00874500;
extern W19B D_008869D0;
extern Sg* D_00872C08;
extern s8 D_00872C04;
extern "C" void func_000D0230(Sg*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(Sg* m, void (*d)(), W19B* b);
inline Sg* get() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_008869D0);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
extern "C" void* D_00872F48;
extern "C" char D_007D4F90[];
extern "C" SP Message_MsgScenarioStageFinishReactionEnd_MakeSharedPtr(u8*);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, void*, SP);
extern "C" u8 SendMsgScenarioStageFinishReactionEnd(char* s) {
    s32 b = get()->x28 == 0x19;
    if (b) return 1;
    u8 res = 0;
    {
        SP p = Message_MsgScenarioStageFinishReactionEnd_MakeSharedPtr(&res);
        InvokeTargetByIdWithFileLine(s + 0x20, D_007D4F90, 0x3B4, func_001ED750(D_00872F48, 0, 0), p);
    }
    return res;
}
/* SendMsgScenarioStageFinishReactionEnd was func_00331E10 (address 0x00331E10); evidence: analysis/naming/names.csv */
