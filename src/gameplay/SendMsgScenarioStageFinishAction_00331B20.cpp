#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" void* D_00872F48;
extern "C" char D_007D4F90[];
extern "C" UnkSharedPtr Message_MsgScenarioStageFinishAction_MakeSharedPtr(const s32& a, const s32& b);
extern "C" s32 func_001ED750(void* a, s32 b, s32 c);
extern "C" void InvokeTargetByIdWithFileLine(void* q, const char* file, s32 line, s32 v, UnkSharedPtr sp);
inline s32 conv331B20(s32 m) {
    switch (m) {
    case 3: return 0;
    case 2: return 1;
    case 1: return 1;
    case 0: return 2;
    }
    return 2;
}
extern "C" void SendMsgScenarioStageFinishAction(char* self, s32 mode) {
    s32 a = 2;
    s32 b = conv331B20(mode);
    UnkSharedPtr p = Message_MsgScenarioStageFinishAction_MakeSharedPtr(a, b);
    InvokeTargetByIdWithFileLine(self + 0x20, D_007D4F90, 0x39F, func_001ED750(D_00872F48, 0, 0), p);
}
/* SendMsgScenarioStageFinishAction was func_00331B20 (address 0x00331B20); evidence: analysis/naming/names.csv */
