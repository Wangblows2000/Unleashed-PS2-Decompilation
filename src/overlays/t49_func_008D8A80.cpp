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
extern "C" void func_001F94C0(void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
struct T49Obj008D8A80 { u32 unk0; };
struct T49Sp008D8A80 { T49Obj008D8A80* px; UnkSharedCount pn; };
struct T49SpB008D8A80 {
    void* px;
    UnkSharedCount pn;
    T49SpB008D8A80(const T49Sp008D8A80& r) : px(r.px), pn(r.pn) {}
};
class O_008D8A80 {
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
    u8 pad20[0xA08 - 0x20];
    s32 iA08;
    u8 padA0C[0xAC0 - 0xA0C];
    CVector_ENM_DAY vAC0;
};
extern "C" void* D_00872F48;
extern "C" u8 D_0093CF90[];
extern "C" f32 D_0093CF80[3];
extern "C" const CVector_ENM_DAY D_007C2DD0;
extern "C" T49Sp008D8A80 Message_MsgGetVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(CVector_ENM_DAY* v);
extern "C" void* func_001ED750(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T49SpB008D8A80 sp);
extern "C" void func_001F94D0(CVector_ENM_DAY* v, f32 s);
extern "C" void Vec3_Normalize(CVector_ENM_DAY* v);
extern "C" void func_001F92E0(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" s32 func_00680488();
extern "C" void func_008D8A80(O_008D8A80* self) {
    self->v26(9, 0, 0, 0.2f);
    CVector_ENM_DAY v;
    InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_0093CF90, 0x1C7, func_001ED750(D_00872F48, 0, 0), Message_MsgGetVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(&v));
    switch (self->iA08) {
    case 0: {
        func_001F94D0(&v, 0.1f);
        s32 a = (s32)D_0093CF80[0] * 2;
        s32 b = (s32)D_0093CF80[1] * 2;
        s32 c = (s32)D_0093CF80[2] * 2;
        func_008CF260(&self->vAC0, D_007C2DD0);
        if (a) self->vAC0.x = (f32)(func_00680488() % a - a / 2);
        if (b) self->vAC0.y = (f32)(func_00680488() % b - b / 2);
        if (c) self->vAC0.z = (f32)(func_00680488() % c - c / 2);
        func_001F92E0(&self->vAC0, &v);
        break;
    }
    case 1:
        Vec3_Normalize(&v);
        func_001F94D0(&v, 10.0f);
        func_008CF260(&self->vAC0, v);
        break;
    case 2:
        func_008CF260(&self->vAC0, D_007C2DD0);
        break;
    }
}
