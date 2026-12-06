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
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct S90A120 { u8 pad[0x44]; f32 unk44; };
class UnkVirt_0090A120 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 f);
    virtual s32 v27();
    virtual s32 v28();
    virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    u8 pad20[0xAB4 - 0x20];
    s32 unkAB4;
    s32 unkAB8;
    u8 padABC[0xC34 - 0xABC];
    S90A120* unkC34;
    u8 unkC38[0x10];
};
struct O90A120 {
    u8 pad0[0x5C];
    u8 unk5C;
    u8 pad5D[3];
    s32 unk60;
};
extern "C" u32 D_0093FAD0[];
extern "C" UnkVirt_0090A120* func_00164070(O90A120* s);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void func_008F2D00(UnkVirt_0090A120* o);
extern "C" void EnmEggFighterSword_CStateAttack_vfunc05_ENM_DAY(O90A120* self) {
    UnkVirt_0090A120* o = func_00164070(self);
    if (o->v28()) {
        switch (self->unk5C) {
        case 0:
            o->v26(o->unkAB8 ? 1 : 0x14, 0, 0, 0.2f);
            self->unk60 = 0;
            o->unkAB4 = 1;
            break;
        case 1:
            o->v26(o->unkAB8 ? 2 : 0x15, 0, 0, 0.2f);
            o->unkAB4 = 0;
            break;
        case 2:
            func_001620C0(o->unkC38, CO_008D2510_008D3660(D_0093FAD0[0]), 0.0f);
            break;
        }
        self->unk5C++;
    }
    if (!self->unk60) {
        if (o->v32() >= o->unkC34->unk44) {
            func_008F2D00(o);
            self->unk60 = 1;
        }
    }
}
