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
extern "C" void func_00517E30(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const void* q) { func_00517E30(this, q); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" void func_001FA490(void* m, const void* p);
struct MD { char b[0x40]; MD(const void* p) { func_001FA490(this, p); } };
struct P4 { f32 a, b, c, d; };
struct Q4 { f32 a, b, c, d; Q4(const P4& p) : a(p.a), b(p.b), c(p.c), d(p.d) {} };
extern "C" void* func_000D6BD0(unsigned int n);
class CC_00322180 {
public:
    char pad[0x50];
    CC_00322180();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CO_008DF1C0_008DE6D0 {
    void* px; void* pn;
    CO_008DF1C0_008DE6D0(CC_00322180* p);
    ~CO_008DF1C0_008DE6D0();
};
extern "C" void func_008DF190(CO_008DF1C0_008DE6D0* a, void* b);
extern "C" u8 D_007C2DE0[];
extern "C" s32 func_00322280(void* p);
extern "C" void func_001FA0B0(void* m, const V& v);
extern "C" void func_001F9E80(void* m, const Q4& q);
extern "C" void func_00322290(void* p, void* a, void* m);
extern "C" void func_003227C0(void* p, MD* m, f32 f);
extern "C" V func_001F9D00(const MD* m);
extern "C" V func_008D0250(void* a, const void* b);
static inline void resetNew(void* t, CC_00322180* p) { func_008DF190(&CO_008DF1C0_008DE6D0(p), t); }
extern "C" void func_008DEFC0(u8* o, void* a) {
    resetNew(o + 0xA50, new CC_00322180);
    if (func_00322280(*(void**)(o + 0xA50))) {
        if (*(void**)(o + 0xA50)) {
            func_001FA490(o + 0x4D0, D_007C2DE0);
            func_001FA0B0(o + 0x4D0, V(o + 0x9A4));
            func_001F9E80(o + 0x4D0, *(P4*)(o + 0x530));
            func_00322290(*(void**)(o + 0xA50), a, o + 0x4D0);
            MD m(D_007C2DE0);
            func_003227C0(*(void**)(o + 0xA50), &m, 0.0f);
            func_008D0250(o + 0xB80, &func_008D0250(o + 0x520, &func_001F9D00(&m)));
        }
    } else {
        UnkSharedPtr().swap(*(UnkSharedPtr*)(o + 0xA50));
        *(s32*)(o + 0x9F0) = 0;
    }
}
