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
// if (func_0098C200(func_00164120(self + 0xF94), D_00999FE0[0]) && func_0098C200(func_00164120(self + 0xF94), a)) discarded-shared_ptr func_001620C0(self + 0xF94, CO(a), 0.0f).
struct CO_0098B680_0098C4C0 { u32 unk0, unk4, unk8; CO_0098B680_0098C4C0(u32 a); ~CO_0098B680_0098C4C0(); };
extern u32 D_00999FE0[];
extern "C" void* func_00164120(void* p);
extern "C" s32 func_0098C200(void* p, u32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_0098B680_0098C4C0& a, f32 f);
extern "C" void func_009899F0(u8* self, u32 a) {
    if (func_0098C200(func_00164120(self + 0xF94), D_00999FE0[0])) {
        if (func_0098C200(func_00164120(self + 0xF94), a)) {
            func_001620C0(self + 0xF94, CO_0098B680_0098C4C0(a), 0.0f);
        }
    }
}
