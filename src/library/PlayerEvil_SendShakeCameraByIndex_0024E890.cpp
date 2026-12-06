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
struct W21Obj { u32 unk0; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; };
struct W21Vec { u8 pad[0x38]; u8* data; s32 count; };
struct W21S { u8 pad[0x560]; W21Vec* unk560; };
struct W21G { u8 pad[0xC4]; u32 unkC4; };
extern W21G* D_00872F48;
extern u8 D_007C83F0[];
extern u8 D_00880F90[];
extern "C" W21SpObj func_00256DB0(void* a, void* b, void* c, void* d, void* e);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, W21SpObj sp);
extern "C" void PlayerEvil_SendShakeCameraByIndex(W21S* self, s32 idx) {
    W21Vec* v = self->unk560;
    if (v->count > 0 && idx < v->count) {
        u8* e = v->data + idx * 16;
        W21SpObj sp = func_00256DB0(e, e + 4, e + 8, D_00880F90, e + 12);
        InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_007C83F0, 0x191E, D_00872F48->unkC4, sp);
    }
}
/* PlayerEvil_SendShakeCameraByIndex was func_0024E890 (address 0x0024E890); evidence: analysis/naming/names.csv */
