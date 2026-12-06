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
class CVector_ENM_DAY;
extern "C" void func_001F94C0(CVector_ENM_DAY* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
struct Hit8DDC90 {
    CVector_ENM_DAY p;
    CVector_ENM_DAY n;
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
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" CVector_ENM_DAY func_001F9C80(void* p);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& s);
extern "C" s32 func_002021D0(CC_00201FE0* r, CVector_ENM_DAY* h, CVector_ENM_DAY* b, CVector_ENM_DAY* c, s32 n);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY& v);
extern "C" s32 func_008DDC90(u8* self, f32* pf, CVector_ENM_DAY* p) {
    u32 fl = func_001FEE70(CC_001FE690(), CC_001FE960(15));
    CC_00201FE0 r(func_001ECFA0(D_00872F48), *(void**)(self + 0x1FC), fl);
    CVector_ENM_DAY a = func_001F9D00(self + 0xC0);
    CVector_ENM_DAY d = func_008D0870(a, func_008CF250(func_001F9C80(self + 0xC0), *pf));
    Hit8DDC90 h;
    func_008CF260(p, a);
    if (func_002021D0(&r, &h.p, &a, &d, 1)) {
        *pf = func_001F93A0(func_008D0AE0(h.n, a));
        func_008CF260(p, h.n);
        return 1;
    }
    return 0;
}
