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
struct SP2 { void* px; UnkSharedCount pn; };
struct UnkSharedPtr {
    UnkSharedPtr(const SP2& r) : px(r.px), pn(r.pn) {}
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
extern "C" char D_0082EAD0[];
extern "C" char D_0082EAE0[];
extern "C" char D_0082EB00[];
extern "C" char* D_00872F48;
extern "C" SP2 Message_MsgPlaySlidingQTE_MakeSharedPtr(const char* a);
extern "C" SP2 Message_MsgPlaySlidingQTE_MakeSharedPtr_2(const char* a);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, void* v, UnkSharedPtr p);
extern "C" void GimSonicCollision2_SetSlidingQTEState(char* self, int flag) {
    void* o = *(void**)(D_00872F48 + 0x17C);
    if (!o) return;
    if (*(u8*)(self + 0x1AF) == flag) return;
    if (flag) {
        InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0xBD, o, Message_MsgPlaySlidingQTE_MakeSharedPtr(D_0082EAD0));
    } else {
        InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0xC0, o, Message_MsgPlaySlidingQTE_MakeSharedPtr_2(D_0082EB00));
    }
    *(u8*)(self + 0x1AF) = flag;
}
/* GimSonicCollision2_SetSlidingQTEState was func_00691EC0 (address 0x00691EC0); evidence: analysis/naming/names.csv */
