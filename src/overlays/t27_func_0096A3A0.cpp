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
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct SPD { void* px; UnkSharedCount pn; };
struct SPB : UnkSharedPtr { SPB(const SPD& r) : UnkSharedPtr(r.px, r.pn) {} };
struct G96A3A0 { u8 p0[0x34]; f32 u34; };
extern "C" void* D_00872F48;
extern "C" char D_00981D00[];
extern "C" V func_009691D0(u8* o, s32 a);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" void func_001F94D0(V* v, f32 s);
extern "C" G96A3A0* func_002EE740();
extern "C" G96A3A0* func_002EE8F0();
extern "C" SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const s32* z, const V& a, const V& b);
extern "C" s32 func_001ED750(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const char* s, s32 n, s32 h, SPB sp);
extern "C" void func_0096A3A0(u8* self) {
    s32 z = 0;
    V v = func_008D2A00(func_009691D0(self, 0), *(V*)(self + 0x520));
    if (*(s32*)(self + 0x9E8) == 0) {
        func_001F94D0(&v, func_002EE740()->u34);
    } else {
        func_001F94D0(&v, func_002EE8F0()->u34);
    }
    V p(*(V*)(self + 0x520));
    InvokeTargetByIdWithFileLine(self + 0x20, D_00981D00, 0x4B6, func_001ED750(D_00872F48, 0, 0), Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(&z, p, v));
}
