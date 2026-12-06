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
struct T11Obj00922C80 { u32 unk0; };
struct T11SpObj00922C80 { T11Obj00922C80* px; UnkSharedCount pn; };
struct T11F00922C80 { f32 v; s32 w; T11F00922C80(f32 a, s32 b) : v(a), w(b) {} };
struct T11Snd00922C80 { u8 pad[0x6F8]; void* p6F8; };
struct O_00922C80 {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0x1654 - 6];
    s32 i1654;
};
extern "C" T11Snd00922C80* D_00872CE8;
extern "C" void* D_00872F48;
extern "C" u8 D_009449D0[];
extern "C" void func_00298E00(void* p, s32 id, T11F00922C80 f);
extern "C" void func_00298C50(void* p, s32 id, s32 n);
extern "C" T11SpObj00922C80 Message_MsgFinishForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY();
extern "C" void* func_001ED750(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T11SpObj00922C80 sp);
inline void StopSe(void* p, s32 id) {
    func_00298E00(p, id, T11F00922C80(30.0f, 0));
}
extern "C" void func_00922C80(O_00922C80* self) {
    if (self->i1654 != -1) {
        void* p = D_00872CE8->p6F8;
        if (p) {
            StopSe(p, self->i1654);
            func_00298C50(p, self->i1654, 0);
        }
        self->i1654 = -1;
    }
    {
        T11SpObj00922C80 sp = Message_MsgFinishForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY();
        InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_009449D0, 0x748, func_001ED750(D_00872F48, 0, 0), sp);
    }
    self->flags |= 1;
}
