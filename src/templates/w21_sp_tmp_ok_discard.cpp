// Family template: bool func(self, other): t (C_@A1@, vptr at +0xC) initialised by func_001F94C0; sp = func_@A2@(t); func_0010BBF0(self + 0x20, D_@A3@, @N0@,
// func_0010BB70(self->u32@N1@ + 0x20), sp) -> ok; if (ok) { func_@A5@(other->unk10, t) (C_@A1@ result discarded); return true; } return false. Roles UNKNOWN (TENTATIVE).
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
extern "C" void func_001F9760(struct C_@A1@* dst, const struct C_@A1@* src);
struct C_@A1@ {
    f32 x, y, z;
    C_@A1@() {}
    C_@A1@(const C_@A1@& o) { func_001F9760(this, &o); }
    virtual ~C_@A1@() {}
};
struct W21Obj { u32 unk0; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; };
extern u8 D_@A3@[];
extern "C" void func_001F94C0(C_@A1@* p);
extern "C" W21SpObj func_@A2@(const C_@A1@& a);
extern "C" void* func_0010BB70(void* p);
extern "C" C_@A1@ func_@A5@(u32 a, const C_@A1@& b);
extern "C" u8 func_0010BBF0(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" bool func_@SELF@(u8* self, u8* other) {
    C_@A1@ t;
    func_001F94C0(&t);
    u8 ok;
    {
        W21SpObj sp = func_@A2@(t);
        ok = func_0010BBF0(self + 0x20, D_@A3@, @N0@, func_0010BB70(*(u8**)(self + @N1@) + 0x20), sp);
    }
    if (ok) {
        func_@A5@(*(u32*)(other + 0x10), t);
        return true;
    }
    return false;
}
