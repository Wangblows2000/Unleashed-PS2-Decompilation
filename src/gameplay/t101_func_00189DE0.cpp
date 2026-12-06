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
struct B12 { u32 w[3]; };
extern void* D_00870BA8;
extern "C" char D_007B1930[];
extern "C" void* func_0016E820(void*);
extern "C" s32 func_00100740(void*, void*);
extern "C" UnkSharedPtr Message_MsgGetReactionPlateInfo_MakeSharedPtr();
extern "C" void func_0016E8B0(void*, const char*, s32, s32, UnkSharedPtr);
extern "C" void func_000DCC90(void*, void*);
extern "C" void* func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_00207570(void*, s32, s32, s32, s32, s32);
static inline void* cur(void* self) {
    B12 k;
    func_000DCC90(&k, D_00870BA8);
    void* q = func_0016E760(self, &k);
    func_000D2760(&k, -1);
    return q;
}
extern "C" void func_00189DE0(void* self, s32 a, s32 b, s32 c, s32 d) {
    void* g = *(void* volatile*)&D_00870BA8;
    if (!func_00100740(func_0016E820(self), g)) return;
    UnkSharedPtr p = Message_MsgGetReactionPlateInfo_MakeSharedPtr();
    func_0016E8B0(self, D_007B1930, 0x1159, a, p);
    func_00207570(cur(self), a, b, c, d, *(s32*)((char*)p.px + 0x3C));
}
