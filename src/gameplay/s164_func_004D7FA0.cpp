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
class UnkVirt_004D7FA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(s32 a, s32 b, s32 c, f32 f);
};
class Self : public UnkVirt_004D7FA0 {
public:
    char a20[0x5C0 - 0x20];
    s32 n5C0;
};
struct Arg { s32 n0; char pad[0xC]; s32 n10; };
extern "C" u32 D_008731BC;
extern "C" f32 D_00870468;
extern "C" char D_00804FD0[];
extern "C" s32 func_002A66B0(s32 a, u32 b);
extern "C" UnkSharedPtr func_001CF060(s32* k);
extern "C" void InvokeTargetByIdWithFileLine(void* p, char* s, s32 n, s32 a, UnkSharedPtr sp);
extern "C" void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
extern "C" s32 func_004D7FA0(Self* self, Arg* a) {
    if (func_002A66B0(a->n10, D_008731BC)) {
        {
            s32 k = 1;
            UnkSharedPtr sp = func_001CF060(&k);
            InvokeTargetByIdWithFileLine(self->a20, D_00804FD0, 0x158, a->n0, sp);
        }
        self->v26(1, 0, 0, D_00870468);
        if (self->n5C0 == 2) {
            func_002C5C30(0x225A9, 0, 0, 0);
        } else {
            func_002C5C30(0x125A9, 0, 0, 0);
        }
    }
    return 1;
}
