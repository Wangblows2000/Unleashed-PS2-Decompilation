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
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" char* D_00872F48;
extern "C" char D_007D4A20[];
extern "C" char D_007D4A38[];
extern "C" char D_007D4A40[];
extern "C" char D_007D4A48[];
extern "C" char D_007D4A50[];
extern "C" C_0084A2C0 func_001F9CF0(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" f32 func_0032D2B0(void*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" UnkSharedPtr func_0032D6D0(const C_0084A2C0&, const C_0084A2C0&, const char*, const char*, const char*, const char*, const char*, const char*);
extern "C" void InvokeTargetByIdWithFileLine(void* a, char* s, int n, void* v, UnkSharedPtr p);
extern "C" void func_0032CE50(char* self) {
    C_0084A2C0 a(*(C_0084A2C0*)(D_00872F48 + 0xD0));
    C_0084A2C0 b = func_0016F6D0(func_001F93C0(func_001F9CF0(self + 0xC0)), func_0032D2B0(self));
    UnkSharedPtr p = func_0032D6D0(a, b, D_007D4A38, D_007D4A40, D_007D4A48, D_007D4A48, D_007D4A48, D_007D4A50);
    InvokeTargetByIdWithFileLine(self + 0x20, D_007D4A20, 0x18D, *(void**)(self + 0x204), p);
}
