// Family template: s0 = (D_@A0@->a ? D_@A0@->a->x : 0); n = func_001F8060(self)->unk50; sp = func_@A1@(self + @N0@, self + @N1@, n);
// func_0010BBF0(self + 0x20, D_@A2@, @N2@, func_0010BB70(s0 + 0x20), sp) with the boost::shared_ptr result copied into the by-value argument and both
// released. Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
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
struct W21A { u32 x; };
struct W21B { W21A* a; };
struct W21Q { u8 unk0[0x50]; s32 unk50; };
struct W21Obj { u32 unk0; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; };
extern W21B* D_@A0@;
extern u8 D_@A2@[];
extern "C" W21Q* func_001F8060(void* p);
extern "C" W21SpObj func_@A1@(void* a, void* b, const s32& n);
extern "C" void* func_0010BB70(void* p);
extern "C" void func_0010BBF0(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" void func_@SELF@(u8* self) {
    W21A* a = D_@A0@->a;
    u32 s0 = a ? a->x : 0;
    s32 n = func_001F8060(self)->unk50;
    W21SpObj sp = func_@A1@(self + @N0@, self + @N1@, n);
    func_0010BBF0(self + 0x20, D_@A2@, @N2@, func_0010BB70((u8*)s0 + 0x20), sp);
}
