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
struct G9603B0 { u8 p0[0x30]; f32 u30; };
struct B9603B0 { char b[0x48]; };
extern "C" char D_00980C58[];
extern "C" char D_00980C90[];
extern "C" s32 func_008D7460(void* p, const char* s);
extern "C" void func_002F7D40(void* p, B9603B0* b, u8* o);
extern "C" V func_0095ED10(u8* o);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" void func_001F94D0(V* v, f32 s);
extern "C" G9603B0* func_002EE590();
extern "C" G9603B0* func_002EE3E0();
extern "C" SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const s32* z, const V& a, const V& b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const char* s, s32 n, s32 h, SPB sp);
extern "C" s32 func_009603B0(u8* self, u8* a) {
    if (!func_008D7460(a + 0x10, D_00980C58)) {
        s32 z;
        B9603B0 buf;
        func_002F7D40(self + 0xCF0, &buf, self);
        z = 0;
        V v = func_008D2A00(func_0095ED10(self), *(V*)(self + 0x520));
        func_001F94D0(&v, *(s32*)(self + 0x9EC) ? func_002EE590()->u30 : func_002EE3E0()->u30);
        V p(*(V*)(self + 0x520));
        InvokeTargetByIdWithFileLine(self + 0x20, D_00980C90, 0x525, *(s32*)a, Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(&z, p, v));
    }
    return 1;
}
