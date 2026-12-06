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
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct T19Obj00942A70 { u32 unk0; };
struct T19SpObj00942A70 { T19Obj00942A70* px; UnkSharedCount pn; };
extern "C" void* D_00872F48;
extern "C" u8 D_0097E870[];
extern "C" void* func_001ED750(void* m, s32 a, s32 b);
extern "C" CVector_ENM_NIGH func_008D29B0(void* p, f32 k);
extern "C" T19SpObj00942A70 Message_MsgAddExternalForceReserve_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const CVector_ENM_NIGH& v, const s32& f);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T19SpObj00942A70 sp);
extern "C" void func_00942A70(u8* self, void* p, f32 k) {
    s32 f;
    void* x = func_001ED750(D_00872F48, 0, 0);
    CVector_ENM_NIGH v = func_008D29B0(p, k);
    f = 0x2000000A;
    T19SpObj00942A70 sp = Message_MsgAddExternalForceReserve_ENM_NIGH_MakeSharedPtr_ENM_NIGH(v, f);
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097E870, 0x6B8, x, sp);
}
