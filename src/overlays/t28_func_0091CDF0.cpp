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
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548(const C_00866548& o);
    virtual ~C_00866548() {}
};
extern "C" void func_001F9760(C_00866548* d, const C_00866548* s);
inline C_00866548::C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
struct X40 { u8 b[0x40]; };
struct S {
    u8 pad0[0x20];
    u8 m20[0x520 - 0x20];
    C_00866548 v520;
    u8 pad530[0xD98 - 0x530];
    s32 fD98;
    u8 padD9C[0xFD0 - 0xD9C];
    u8 mFD0[4];
};
struct Msg { s32 f0; u8 pad4[0xC]; u8 m10[4]; };
struct G { u8 pad[0x30]; f32 f30; };
extern "C" char D_00979FD8[];
extern "C" char D_0097A000[];
extern "C" char D_0097A020[];
extern "C" s32 func_008D7460(void* str, const char* s);
extern "C" void func_002F7D40(void* p, X40* out, S* s);
extern "C" C_00866548 func_00922820(S* s);
extern "C" C_00866548 func_008D2A00(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_001F93C0(const C_00866548& a);
extern "C" G* func_002EF9B0();
extern "C" C_00866548 func_008D29B0(const C_00866548& a, f32 k);
extern "C" C_00866548 func_008D0250(C_00866548* a, const C_00866548& b);
extern "C" UnkSharedPtr Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const s32& z, const C_00866548& c, const C_00866548& d);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const char* name, s32 n, s32 id, UnkSharedPtr sp);
extern "C" s32 func_0091CDF0(S* s, Msg* m) {
    if (func_008D7460(m->m10, D_00979FD8) == 0) {
        X40 x;
        func_002F7D40(s->mFD0, &x, s);
        s32 z = 0;
        C_00866548 d = func_008D2A00(func_00922820(s), s->v520);
        func_008D0250(&d, func_008D29B0(func_001F93C0(d), func_002EF9B0()->f30));
        C_00866548 c(s->v520);
        UnkSharedPtr r = Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(z, c, d);
        InvokeTargetByIdWithFileLine(s->m20, D_0097A000, 0x287, m->f0, r);
    } else if (func_008D7460(m->m10, D_0097A020) == 0) {
        s->fD98 = 0;
    }
    return 1;
}
