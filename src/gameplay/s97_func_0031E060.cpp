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
extern "C" void func_001F9760(void* r, void* v);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(CVector* v) { func_001F9760(this, v); } CVector() {} };
extern "C" char D_007D3730[];
extern "C" UnkSharedPtr Message_MsgGetPosition_MakeSharedPtr(void* p);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, int v, UnkSharedPtr p);
extern "C" CVector func_000ED2F0(void* p, void* q);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" CVector func_0031E060(char* t, char* a, void* c) {
    {
        UnkSharedPtr p = Message_MsgGetPosition_MakeSharedPtr(t + 0x130);
        InvokeTargetByIdWithFileLine(a + 0x20, D_007D3730, 0xEB, *(int*)(t + 0x154), p);
    }
    CVector v = func_000ED2F0(t + 0x130, c);
    Vec3_Normalize(&v);
    return CVector(&v);
}
