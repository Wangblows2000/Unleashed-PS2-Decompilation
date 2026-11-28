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
// Initialiser: func_001F7BD0(self, 2, 0x1000003E8) ... zero fields, func_00985DA0(self), func_009897D0(self, 1), discarded-shared_ptr func_001620C0(self + 0xAD8, CO(D_0099D8E8), 0.0f).
struct CO_00992360_00994490 { u32 unk0, unk4, unk8; CO_00992360_00994490(const void* a); ~CO_00992360_00994490(); };
extern u32 D_0099D8E8[];
extern "C" void func_001F7BD0(void* p, s32 a, u32 b);
extern "C" void func_00985DA0(void* p);
extern "C" void func_009897D0(void* p, s32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00992360_00994490& a, f32 f);
extern "C" void func_00987E60(u8* self) {
    func_001F7BD0(self, 2, 0x010003E8);
    *(u32*)(self + 0x59E0) = 0;
    *(u32*)(self + 0x5A00) = 0;
    *(u32*)(self + 0x5A04) = 0;
    *(u8*)(self + 0x5A30) = 0;
    *(u8*)(self + 0x5A31) = 0;
    *(u8*)(self + 0x5A32) = 0;
    *(u8*)(self + 0x5B98) = 0;
    func_00985DA0(self);
    func_009897D0(self, 1);
    func_001620C0(self + 0xAD8, CO_00992360_00994490(D_0099D8E8), 0.0f);
}
