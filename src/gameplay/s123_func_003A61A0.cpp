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
extern "C" char D_007EFF08[];
extern "C" char D_007F01E8[];
extern "C" char D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" int D_008733F8;
extern "C" int func_0010D330(void* a);
extern "C" void func_00218350(void* a, void* b, int c);
extern "C" void func_002178B0(void* a, void* b);
extern "C" char* func_001ED970(void* a);
extern "C" UnkSharedPtr Message_MsgTellCSD_MakeSharedPtr(int* a);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, int v, UnkSharedPtr p);
extern "C" void func_003A61A0(char* self) {
    *(u8*)(self + 0xA48) = 0;
    if (func_0010D330(D_0087F7B0)) {
        func_00218350(self + 0x854, D_007EFF08, 0);
        func_002178B0(self + 0x854, D_007EFF08);
    } else {
        func_00218350(*(char**)(self + 0x86C), D_007EFF08, 0);
        func_002178B0(*(char**)(self + 0x86C), D_007EFF08);
    }
    int one = 1;
    char* o = func_001ED970(D_00872F48);
    int v = D_008733F8;
    {
        UnkSharedPtr p = Message_MsgTellCSD_MakeSharedPtr(&one);
        InvokeTargetByIdWithFileLine(o + 0x20, D_007F01E8, 0xA0A, v, p);
    }
}
