#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
typedef UnkSharedPtr W21Sp;
extern u8 D_007CF958[];
extern u8 D_007CF960[];
extern "C" void* func_00164070(void* a);
extern "C" W21Sp Message_MsgPushCameraController_MakeSharedPtr(void* a, void* b);
extern "C" void* func_0016EA00(void* e);
extern "C" void func_0016E960(void* e, void* name, s32 a, f32 f, void* o, W21Sp sp);
extern "C" void CPlayerSpeedStateGoal_SendMsgPushCameraController(void* self) {
    u8* e = (u8*)func_00164070(func_00164070(self));
    W21Sp sp = Message_MsgPushCameraController_MakeSharedPtr((u8*)func_00164070(self) + 0x68, D_007CF958);
    func_0016E960(e, D_007CF960, 0x5A, 0.0f, func_0016EA00(e), sp);
}
/* CPlayerSpeedStateGoal_SendMsgPushCameraController was func_002DEA40 (address 0x002DEA40); evidence: analysis/naming/names.csv */
