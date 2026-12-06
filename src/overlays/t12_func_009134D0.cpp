/* t12: ENM_NIGH 0x009134D0, 356 bytes. Build an effect parameter set for a variant (0 or other), create the shared emitter object and spawn effect 0x5FA on the sub-object at +0x20; roles TENTATIVE. */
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
struct T12Obj009134D0 { u32 unk0; };
struct T12SpObj009134D0 { T12Obj009134D0* px; UnkSharedCount pn; };
struct T12Mgr009134D0 { u8 pad[0xC4]; void* unkC4; };
extern "C" f32 D_00870784;
extern "C" f32 D_0087078C;
extern "C" f32 D_00870788;
extern "C" u8 D_00880F90[];
extern "C" u8 D_009790C0[];
extern "C" T12Mgr009134D0* D_00872F48;
extern "C" T12SpObj009134D0 func_0090AE30(const f32& a, const f32& b, const s32& c, const void* d, const f32& e);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T12SpObj009134D0 sp);
extern "C" void func_009134D0(u8* self, s32 mode) {
    f32 a;
    f32 b;
    f32 e;
    s32 c;
    if (mode == 0) {
        a = D_00870784;
        b = 5.0f;
        c = 7;
        e = D_00870788;
    } else {
        a = D_0087078C;
        b = 3.0f;
        c = 5;
        e = D_00870788;
    }
    T12SpObj009134D0 sp = func_0090AE30(a, b, c, D_00880F90, e);
    InvokeTargetByIdWithFileLine(self + 0x20, D_009790C0, 0x5FA, D_00872F48->unkC4, sp);
}
