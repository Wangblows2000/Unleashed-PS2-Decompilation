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
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
extern "C" G* D_0077F760[];
extern "C" u8 D_00975590[];
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008EAFF0;
extern "C" void func_008EAFC0(CC_008EAFF0* b);
extern "C" void func_008EAC30(CC_008EAFF0* b, unsigned long n, s32 v);
struct CC_008EAFF0 {
    u64 w[2];
    CC_008EAFF0();
    void set(unsigned long n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00975590);
            func_0067B560();
        }
        func_008EAC30(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008EAFF0 makeBits2(Idx a, Idx b) {
    s32 arr[2];
    arr[0] = a.v;
    arr[1] = b.v;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 2; i++) t.set(arr[i]);
    return t;
}
struct Bits {
    CC_008EAFF0 m;
    Bits(Idx a, Idx b) { m = makeBits2(a, b); }
};
extern "C" s32 D_008731D0;
extern "C" s32 D_008731D4;
extern "C" s32 D_008731B8;
extern "C" void* D_00872F48;
extern "C" char D_0097E870[];
extern "C" const CVector_ENM_NIGH D_007C2DD0;
extern "C" s32 func_002A61B0(s32, const CC_008EAFF0&);
extern "C" UnkSharedPtr Message_MsgDamage_ENM_NIGH_MakeSharedPtr_5_ENM_NIGH(s32*, const CVector_ENM_NIGH&, const CVector_ENM_NIGH&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, UnkSharedPtr);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" void func_00942D90(char* s) {
    s32 x = func_002A61B0(D_008731B8, Bits(Idx(D_008731D0), Idx(D_008731D4)).m);
    CVector_ENM_NIGH a(D_007C2DD0);
    CVector_ENM_NIGH b(D_007C2DD0);
    s32 id = func_001ED750(D_00872F48, 0, 0);
    UnkSharedPtr r = Message_MsgDamage_ENM_NIGH_MakeSharedPtr_5_ENM_NIGH(&x, a, b);
    InvokeTargetByIdWithFileLine(s + 0x20, D_0097E870, 0x6DE, id, r);
}
