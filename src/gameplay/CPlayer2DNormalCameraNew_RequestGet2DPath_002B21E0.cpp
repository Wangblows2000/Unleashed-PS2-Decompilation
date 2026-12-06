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
struct Z {};
extern "C" char D_007CDB40[];
extern "C" char* func_00164070();
extern "C" SP2 Message_MsgGet2DPathNT_Position_MakeSharedPtr(void* a, void* b, void* c, void* d);
extern "C" SP2 Message_MsgGet2DPathPNT_MakeSharedPtr(Z* a, void* b, void* c, void* d);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, void* v, UnkSharedPtr p);
extern "C" void CPlayer2DNormalCameraNew_RequestGet2DPath(char* self) {
    char* g = func_00164070();
    void* o = *(void**)(g + 0x344);
    if (*(u8*)(self + 0x60) == 0) {
        InvokeTargetByIdWithFileLine(g + 0x20, D_007CDB40, 0x241, o, Message_MsgGet2DPathNT_Position_MakeSharedPtr(self + 0x64, self + 0xC0, self + 0xD0, self + 0xE0));
    } else {
        Z z;
        InvokeTargetByIdWithFileLine(g + 0x20, D_007CDB40, 0x24E, o, Message_MsgGet2DPathPNT_MakeSharedPtr(&z, self + 0xC0, self + 0xD0, self + 0xE0));
    }
}
/* CPlayer2DNormalCameraNew_RequestGet2DPath was func_002B21E0 (address 0x002B21E0); evidence: analysis/naming/names.csv */
