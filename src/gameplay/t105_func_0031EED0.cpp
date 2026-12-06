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
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_00886810;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AF780(S509*, s32, M*, void*, s32);
extern "C" char D_007D3748[];
extern "C" char D_007D3758[];
extern "C" char D_007D3730[];
extern "C" UnkSharedPtr func_0031F5D0(const char* a, const char* b);
extern "C" void* func_0010BB70(void* p);
extern "C" void InvokeTargetByIdWithFileLine(void* a, const char* f, s32 line, void* b, UnkSharedPtr sp);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001FA410(M* m, const C_0084A2C0& v);
struct Self { char p0[0x150]; void* x150; s32 x154; char p158[0x170 - 0x158]; char x170[0x10]; };
static inline S509* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00886810);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0031EED0(Self* self, char* p) {
    if (self->x154) {
        UnkSharedPtr sp = func_0031F5D0(D_007D3748, D_007D3758);
        InvokeTargetByIdWithFileLine(self->x150, D_007D3730, 0x253, func_0010BB70(p + 0x20), sp);
        M m;
        func_001FA410(&m, func_001F9D00(self->x170));
        func_002AF780(inst(), 0x146, &m, p, 1);
    }
}
