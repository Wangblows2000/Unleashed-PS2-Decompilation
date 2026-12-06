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
struct Self38C060 { char pad[0x20]; char a20[0x84]; void* arr[1]; };
struct Arg38C060 { s32 n0; s32 n4; s32 n8; s32 nC; s32 n10; };
extern "C" s32 D_0087F7BC[];
extern "C" s32 D_00890D60[];
extern "C" char D_007EE3D0[];
extern "C" UnkSharedPtr Message_MsgGetVariable_MakeSharedPtr(s32* k);
extern "C" void InvokeTargetByIdWithFileLine(void* p, char* s, s32 n, void* a, UnkSharedPtr sp);
extern "C" s32 CScenarioPlay_OpCalcVariable(Self38C060* self, Arg38C060* a) {
    s32 k = 0;
    switch (a->nC) {
    case 1: {
        void* o = self->arr[a->n10];
        UnkSharedPtr sp = Message_MsgGetVariable_MakeSharedPtr(&k);
        InvokeTargetByIdWithFileLine(self->a20, D_007EE3D0, 0x5A2, o, sp);
        break;
    }
    case 2:
        k = D_0087F7BC[0];
        break;
    default:
        k = a->n8;
        break;
    }
    s32* p = &D_00890D60[a->n0];
    switch (a->n4) {
    case 0:
        *p = k;
        break;
    case 1:
        *p = *p + k;
        break;
    case 2:
        *p = *p - k;
        break;
    case 3:
        *p = *p * k;
        break;
    case 4:
        *p = *p / k;
        break;
    }
    return 1;
}
/* CScenarioPlay_OpCalcVariable was func_0038C060 (address 0x0038C060); evidence: analysis/naming/names.csv */
