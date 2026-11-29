#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
#endif
class C_008621F8;
extern "C" void func_001F94C0(C_008621F8* v);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    virtual ~C_008621F8() {}
};
struct Hit8DDC90 {
    C_008621F8 p;
    C_008621F8 n;
    u32 extra[4];
};
struct CC_001FE960 {
    u32 v[4];
    CC_001FE960(s32 n);
};
struct CC_001FE690 {
    u32 v[4];
    CC_001FE690();
};
extern "C" u32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
struct CC_00201FE0 {
    void* px;
    UnkSharedCount pn;
    CC_00201FE0(void* a, void* b, u32 c);
};
extern "C" void* D_00872F48;
extern "C" void* func_001ECFA0(void* p);
extern "C" C_008621F8 func_001F9D00(void* p);
extern "C" C_008621F8 func_001F9C80(void* p);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 f);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008CF260(C_008621F8* d, const C_008621F8& s);
extern "C" s32 func_002021D0(CC_00201FE0* r, C_008621F8* h, C_008621F8* b, C_008621F8* c, s32 n);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" f32 func_001F93A0(const C_008621F8& v);
extern "C" s32 func_008DDC90(u8* self, f32* pf, C_008621F8* p) {
    u32 fl = func_001FEE70(CC_001FE690(), CC_001FE960(15));
    CC_00201FE0 r(func_001ECFA0(D_00872F48), *(void**)(self + 0x1FC), fl);
    C_008621F8 a = func_001F9D00(self + 0xC0);
    C_008621F8 d = func_008D0870(a, func_008CF250(func_001F9C80(self + 0xC0), *pf));
    Hit8DDC90 h;
    func_008CF260(p, a);
    if (func_002021D0(&r, &h.p, &a, &d, 1)) {
        *pf = func_001F93A0(func_008D0AE0(h.n, a));
        func_008CF260(p, h.n);
        return 1;
    }
    return 0;
}
