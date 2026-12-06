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
struct Sp { void* px; UnkSharedCount pn; };
extern "C" void func_001856E0(void*, s32);
extern "C" void func_00185C20(void*);
extern "C" void func_00176E00(void*);
extern "C" s32 func_001E6A50(void*);
extern "C" Sp Message_MsgCameraEndQuickStep_MakeSharedPtr();
extern "C" void* func_0016EA00(void*);
extern "C" void func_0016E960(void*, const char*, s32, void*, Sp, f32);
extern "C" void* func_00164070(void*);
extern char D_007B6C10[];
extern "C" void CSonicContext_CStateQuickStep_Leave(void* a) {
    void* s0 = func_00164070(a);
    func_001856E0(s0, 0x2C);
    func_001856E0(s0, 5);
    func_00185C20(s0);
    func_00176E00(a);
    if (!func_001E6A50(s0)) {
        Sp sp = Message_MsgCameraEndQuickStep_MakeSharedPtr();
        func_0016E960(s0, D_007B6C10, 0x94, func_0016EA00(s0), sp, 0.0f);
    }
}
/* CSonicContext_CStateQuickStep_Leave was func_001B3540 (address 0x001B3540); evidence: analysis/naming/names.csv */
