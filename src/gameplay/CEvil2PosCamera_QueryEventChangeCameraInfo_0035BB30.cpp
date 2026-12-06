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
struct L { char pad[0x48]; };
extern "C" char D_007C2DE0[];
extern "C" char D_007E9CD0[];
extern "C" char* func_00164070(void* a);
extern "C" void func_001FA490(void* d, void* s);
extern "C" UnkSharedPtr Message_MsgGetEventChangeCameraInfo_MakeSharedPtr(int* q, void* r);
extern "C" void func_0010BEE0(void* a, char* s, int n, int m, UnkSharedPtr p);
extern "C" int CEvil2PosCamera_QueryEventChangeCameraInfo(void* t, void* a, int c) {
    char* o = func_00164070(a);
    int cv = c;
    L l;
    func_001FA490(&l, D_007C2DE0);
    UnkSharedPtr p = Message_MsgGetEventChangeCameraInfo_MakeSharedPtr(&cv, &l);
    func_0010BEE0(o + 0x20, D_007E9CD0, 0x17D, 8, p);
    func_001FA490(t, &l);
    return 0;
}
/* CEvil2PosCamera_QueryEventChangeCameraInfo was func_0035BB30 (address 0x0035BB30); evidence: analysis/naming/names.csv */
