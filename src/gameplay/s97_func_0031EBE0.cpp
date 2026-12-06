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
struct W19M { u32 d[8]; };
struct W19B { u32 d[4]; };
extern W19M D_0087C7C0;
extern W19B D_00886800;
extern W19M* D_00872D88;
extern s8 D_00872D50;
extern "C" char D_007D3730[];
extern "C" void CMessageManager_Construct(W19M* m);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" int func_0010A090(W19M* m, int a);
extern "C" UnkSharedPtr Message_MsgSetYouEscaped_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, int v, UnkSharedPtr p);
extern "C" void func_0031EBE0(char* t, char* a) {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00886800);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    if (func_0010A090(D_00872D88, *(int*)(t + 0x154))) {
        UnkSharedPtr p = Message_MsgSetYouEscaped_MakeSharedPtr();
        InvokeTargetByIdWithFileLine(a + 0x20, D_007D3730, 0x21F, *(int*)(t + 0x154), p);
    }
}
