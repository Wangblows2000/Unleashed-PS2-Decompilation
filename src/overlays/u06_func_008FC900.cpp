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
    CVector_ENM_NIGH& operator=(const CVector_ENM_NIGH& o);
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
extern "C" void func_008EAC30(CC_008EAFF0* b, s32 n, s32 v);
struct CC_008EAFF0 {
    u64 w[2];
    CC_008EAFF0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00975590);
            func_0067B560();
        }
        func_008EAC30(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008EAFF0 make(Idx k) {
    s32 a[1];
    a[0] = k.v;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct Bits {
    CC_008EAFF0 m;
    Bits(Idx a) { m = make(a); }
};
extern "C" u32 func_002A5FC0(const CC_008EAFF0& m);
extern "C" char D_00976B08[];
extern "C" char D_00976B40[];
struct M48 { u8 b[0x48]; };
extern "C" s32 func_008D7460(void* p, const char* s);
extern "C" void func_002F7D40(void* p, M48* out, void* s);
extern "C" CVector_ENM_NIGH func_008DFEF0(void* s);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const CVector_ENM_NIGH& s);
extern "C" UnkSharedPtr Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(s32*, const CVector_ENM_NIGH&, const CVector_ENM_NIGH&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, UnkSharedPtr);
struct A { s32 i0; char pad[0xC]; char s10[4]; };
extern "C" s32 func_008FC900(char* s, A* a) {
    if (func_008D7460(a->s10, D_00976B08) == 0) {
        M48 tmp;
        func_002F7D40(s + 0xCF0, &tmp, s);
        s32 x = func_002A5FC0(Bits(Idx(0x10)).m);
        CVector_ENM_NIGH d = func_008D2A00(func_008DFEF0(s), *(CVector_ENM_NIGH*)(s + 0x520));
        func_008D0250(&d, func_008D29B0(func_001F93C0(d), 3.0f));
        CVector_ENM_NIGH p(*(CVector_ENM_NIGH*)(s + 0x520));
        UnkSharedPtr r = Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(&x, p, d);
        InvokeTargetByIdWithFileLine(s + 0x20, D_00976B40, 0x3DC, a->i0, r);
    }
    return 1;
}
