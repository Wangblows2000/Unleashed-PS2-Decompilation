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
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M40 { char b[0x40]; };
class UnkVirt_0046FC20 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36(s32 a);
};
class O : public UnkVirt_0046FC20 { public: char p0[0xD0 - 4]; char* mD0; };
struct Self { char p0[0x70]; CVector m70; CVector m80; f32 m90; };
extern "C" {
extern char D_007FD150[];
O* func_00164070(void* self);
s32 func_001DD5C0(O* o);
void func_001DCE50(O* o, s32 a);
void func_0016E2C0(O* o, s32 a);
s32 func_0018D5E0(O* o);
UnkSharedPtr Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(M40* m);
bool InvokeTargetByIdWithFileLine(void* a, char* s, int n, s32 v, UnkSharedPtr p);
CVector func_001F9C80(const M40* m);
CVector func_001F9C90(const M40* m);
CVector func_001F93C0(const CVector& a);
CVector func_000DB420(const CVector& a, const CVector& b);
CVector func_00190210(O* o);
f32 func_001F9300(const CVector& a, const CVector& b);
void func_001F94D0(CVector* a, f32 f);
void func_001859B0(O* o, CVector* a);
f32 func_0016E3B0(O* o);
void CPlayerSpeedStateHangOnBase_Enter(Self* self);
}
extern "C" void func_0046FC20(Self* self) {
    O* o = func_00164070(self);
    if (func_001DD5C0(o)) func_001DCE50(o, 0);
    func_0016E2C0(o, 0x2B);
    o->v36(6);
    s32 id = func_0018D5E0(o);
    M40 m;
    {
        UnkSharedPtr p = Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(&m);
        InvokeTargetByIdWithFileLine(o->mD0 + 0x20, D_007FD150, 0x36, id, p);
    }
    func_000DB420(self->m80, func_001F93C0(func_001F9C80(&m)));
    func_000DB420(self->m70, func_001F93C0(func_001F9C90(&m)));
    {
        CVector d = func_001F93C0(func_00190210(o));
        if (func_001F9300(self->m70, d) <= 0.0f) func_001F94D0(&self->m70, -1.0f);
        else func_001F94D0(&self->m80, -1.0f);
        func_001859B0(o, &self->m70);
    }
    self->m90 = func_0016E3B0(o);
    o->v36(0x11);
    CPlayerSpeedStateHangOnBase_Enter(self);
}
