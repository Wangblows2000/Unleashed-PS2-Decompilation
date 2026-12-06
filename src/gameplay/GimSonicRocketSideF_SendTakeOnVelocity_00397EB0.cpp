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
extern "C" char D_007EF650[];
extern "C" void* D_00872F48;
extern "C" char* func_001ED750(void* a, int b, int c);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9CF0(void* a);
extern "C" CVector func_001F93C0(const CVector& a);
extern "C" CVector func_0016F6D0(const CVector& a, f32 f);
extern "C" UnkSharedPtr Message_MsgSetExternalTakeOnVelocity_MakeSharedPtr2(const CVector& a);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, char* v, UnkSharedPtr p);
extern "C" void GimSonicRocketSideF_SendTakeOnVelocity(char* self) {
    char* o = func_001ED750(D_00872F48, 0, 0);
    CVector c = func_0016F6D0(func_001F93C0(func_001F9CF0(self + 0x1F0)), *(f32*)(self + 0x274));
    {
        UnkSharedPtr p = Message_MsgSetExternalTakeOnVelocity_MakeSharedPtr2(c);
        InvokeTargetByIdWithFileLine(self + 0x20, D_007EF650, 0x1CB, o, p);
    }
}
/* GimSonicRocketSideF_SendTakeOnVelocity was func_00397EB0 (address 0x00397EB0); evidence: analysis/naming/names.csv */
