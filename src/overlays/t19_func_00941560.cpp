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
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M48 { char b[0x48]; };
struct Q10 { f32 a, b, c, d; };
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const void* a); ~CO_008D6760_008D7720(); };
extern "C" u8 D_0097E8B8[];
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_009416B0(M48* m, void* s);
extern "C" CVector_ENM_NIGH func_001F9D00(const M48* m);
extern "C" void func_00278B40(void* s, const CVector_ENM_NIGH& v);
extern "C" Q10 func_001F8B90(const M48* m);
extern "C" void func_00278BB0(void* s, const Q10& q);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
extern "C" s32 func_00941560(u8* self, u8* a) {
    func_008D0250(self + 0xA90, *(void**)(a + 0x10));
    *(s32*)(self + 0xC40) = *(s32*)(a + 0x14);
    *(s32*)(self + 0xC38) = *(u8*)(a + 0x18);
    *(s32*)(self + 0xC30) = 0;
    M48 m;
    func_009416B0(&m, self);
    func_00278B40(self, func_001F9D00(&m));
    func_00278BB0(self, func_001F8B90(&m));
    func_001620C0(self + 0xA20, CO_008D6760_008D7720(D_0097E8B8), 0.0f);
    return 1;
}
