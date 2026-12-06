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
extern "C" void func_001F94C0(void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* t, const CVector_ENM_DAY& o);
struct S91F6D0 {
    u8 p0[0xA7C];
    f32 uA7C;
    UnkSharedPtr uA80;
    u8 pA88[0xC90 - 0xA88];
    s32 uC90;
    u8 pC94[0xCA0 - 0xC94];
    CVector_ENM_DAY uCA0;
    u8 uCB0[0xCC8 - 0xCB0];
    f32 uCC8;
};
extern "C" void* D_00872F48;
extern "C" f32 fabsf(f32);
extern "C" UnkSharedPtr func_001EDAF0(void* m, s32 id);
extern "C" CVector_ENM_DAY func_00920F40(S91F6D0* s);
extern "C" f32 func_00238B10(void* p, f32 k, const CVector_ENM_DAY& v);
extern "C" void func_002384D0(void* p, f32 k);
extern "C" f32 func_00238420(void* p);
extern "C" void func_00238480(void* p, CVector_ENM_DAY* v);
extern "C" void func_00238560(void* p, f32 k, CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" void func_002382F0(void* p, void* q);
extern "C" s32 func_0091F6D0(S91F6D0* s, s32 id) {
    if (s->uC90 == id) return 1;
    UnkSharedPtr p = func_001EDAF0(D_00872F48, id);
    if (*(void* volatile*)&p.px) {
        s->uA80 = p;
        CVector_ENM_DAY x = func_00920F40(s);
        func_002384D0(s->uA80.px, func_00238B10(s->uA80.px, 1.0f, x));
        CVector_ENM_DAY a;
        CVector_ENM_DAY b;
        CVector_ENM_DAY c;
        f32 a0 = fabsf(s->uA7C);
        f32 k = func_00238420(s->uA80.px);
        k += a0;
        func_00238480(s->uA80.px, &a);
        func_00238560(s->uA80.px, k, &b);
        func_008CF260(&c, func_008D0AE0(b, a));
        s->uCC8 = -func_001F93A0(&c);
        c.y = 0.0f;
        func_008CF260(&s->uCA0, func_001F93C0(&c));
        func_002382F0(s->uA80.px, s->uCB0);
        s->uC90 = id;
        return 1;
    }
    return 0;
}
