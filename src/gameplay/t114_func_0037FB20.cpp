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
    UnkSharedCount() : pi_(0) {}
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
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class CVector;
extern "C" void func_001F9760(CVector* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const void* s) { func_001F9760(this, s); }
    virtual ~CVector() {}
};
struct U { s32 v; };
struct Bits;
extern "C" void func_00193BA0(Bits*);
extern "C" void func_00193B70(Bits*);
extern "C" void func_00192810(Bits*, u32, s32);
struct Z { Z() {} };
struct Bits {
    u8 b[16];
    Bits() { func_00193BA0(this); }
    Bits(U a0, U a1, Z);
} __attribute__((aligned(16)));
inline const UnkSharedPtr& cr(const UnkSharedPtr& x) { return x; }
extern "C" {
extern U D_00873210;
extern U D_00873218;
extern char* D_0077F760[];
extern char D_007B1F90[];
extern char D_007ECEF0[];
extern char D_007ECE78[];
void func_002EDED0();
void func_0067D008(void*, char*);
void func_0067B560();
s32 func_00100740(void*, char*);
s32 func_002A5FC0(Bits*);
UnkSharedPtr Message_MsgDamage_MakeSharedPtr_4(s32*, CVector*, void*);
void InvokeTargetByIdWithFileLine(void* p, char* n, s32 k, s32 id, UnkSharedPtr sp);
}
inline Bits build(U a0, U a1) {
    U a[2];
    a[0] = a0;
    a[1] = a1;
    Bits r;
    func_00193B70(&r);
    for (u32 i = 0; i < 2; i++) {
        u32 k = a[i].v;
        if (k >= 0x80) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007B1F90);
            func_0067B560();
        }
        func_00192810(&r, k, 1);
    }
    return r;
}
inline Bits::Bits(U a0, U a1, Z) {
    func_00193BA0(this);
    *this = build(a0, a1);
}
extern "C" s32 EnmBraveHeart_HandleExplodeEvent(char* self, char* ev) {
    if (func_00100740(ev + 0x10, D_007ECE78) == 0) {
        func_002EDED0();
        CVector v(self + 0x520);
        Bits b1(D_00873210, D_00873218, Z());
        s32 u = func_002A5FC0(&b1);
        InvokeTargetByIdWithFileLine(self + 0x20, D_007ECEF0, 0x50C, *(s32*)ev, cr(Message_MsgDamage_MakeSharedPtr_4(&u, &v, self + 0xA50)));
    }
    return 1;
}
/* EnmBraveHeart_HandleExplodeEvent was func_0037FB20 (address 0x0037FB20); evidence: analysis/naming/names.csv */
