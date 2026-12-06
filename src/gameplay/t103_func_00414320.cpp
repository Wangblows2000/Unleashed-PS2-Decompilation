#include "common.h"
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
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct M { char b[0x40]; M(const M& o); };
extern "C" void* D_00872F48;
extern "C" char D_007F75D0[];
struct S { char pad[0x20]; char o20[0x28C - 0x20]; f32 f28C; f32 f290; };
extern "C" s32 func_001ED750(void* o, s32 a, s32 b);
extern "C" M func_004145C0(S* s);
extern "C" CVector func_001F9C80(const M& m);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" CVector func_0016F6D0(const CVector& v, f32 t);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" CVector func_000DB420(void* out, const CVector& src);
extern "C" UnkSharedPtr Message_MsgSetExternalTakeOnVelocity_MakeSharedPtr(const CVector& v);
extern "C" void InvokeTargetByIdWithFileLine(void* o, const char* f, s32 line, s32 x, UnkSharedPtr p);
extern "C" void GimSonicPulley_SendExternalTakeOnVelocity(S* s) {
    s32 k = func_001ED750(D_00872F48, 0, 0);
    M m = func_004145C0(s);
    CVector v = func_0016F6D0(func_001F93C0(func_001F9C80(m)), s->f290);
    if (s->f28C <= 0.0f) {
        func_000DB420(&v, func_0016FF70(v));
    }
    UnkSharedPtr r = Message_MsgSetExternalTakeOnVelocity_MakeSharedPtr(v);
    InvokeTargetByIdWithFileLine(s->o20, D_007F75D0, 0x19D, k, r);
}
/* GimSonicPulley_SendExternalTakeOnVelocity was func_00414320 (address 0x00414320); evidence: analysis/naming/names.csv */
