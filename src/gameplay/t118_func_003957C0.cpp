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
extern "C" void func_001F94C0(void* p);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct Q { f32 v[4]; Q(const Q&); };
struct M { f32 m[16]; };
struct R;
extern "C" {
void* func_001ED750(void* p, int a, int b);
CVector func_001F9D00(void* p);
f32 func_001F93A0(R* p);
CVector func_001F93C0(R* p);
CVector func_001DA7A0(const CVector& a, const CVector& b);
Q func_001F8B20(const CVector& a, f32 f);
M func_001FA1B0(const Q& q);
CVector func_001DA790(const M& m, R* r);
CVector func_000DB420(const CVector& a, const CVector& b);
UnkSharedPtr Message_MsgSpringImpulse_MakeSharedPtr2(const CVector& a, const CVector& b, f32* c, f32* d, char* e, char* f, char* g, char* h);
void func_0010BD30(void* p, char* s, int n, void* q, f32 f, UnkSharedPtr sp);
}
extern void* D_00872F48;
extern char D_007EF430[]; extern char D_007EF450[]; extern char D_007EF458[]; extern char D_007EF460[]; extern char D_007EF468[];
extern "C" void GimSonicBobsleigh_SendSpringImpulse(char* self) {
    if (!*(s32*)(self + 0x1A4)) return;
    void* s0 = func_001ED750(D_00872F48, 0, 0);
    CVector a = func_001F9D00(self + 0xC0);
    CVector b;
    f32 c = *(f32*)(self + 0x1AC);
    f32 d = *(f32*)(self + 0x1B0) / func_001F93A0((R*)(self + 0x200));
    CVector e = func_001DA7A0(CVector(0.0f, 1.0f, 0.0f), func_001F93C0((R*)(self + 0x200)));
    Q q = func_001F8B20(e, 0.017453292f * -*(f32*)(self + 0x1A8));
    func_000DB420(b, func_001DA790(func_001FA1B0(q), (R*)(self + 0x200)));
    UnkSharedPtr p = Message_MsgSpringImpulse_MakeSharedPtr2(a, b, &c, &d, D_007EF450, D_007EF458, D_007EF460, D_007EF468);
    func_0010BD30(self + 0x20, D_007EF430, 0x252, s0, 0.0f, p);
}
/* GimSonicBobsleigh_SendSpringImpulse was func_003957C0 (address 0x003957C0); evidence: analysis/naming/names.csv */
