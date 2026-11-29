#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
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
    UnkSharedCount(const UnkSharedCount& r);
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    ~UnkSharedPtr() {}
};
struct CO_000DCC90_000D2760 {
    u32 w0; char c[4]; char* p;
    CO_000DCC90_000D2760(char* s);
    ~CO_000DCC90_000D2760();
};
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0&);
    virtual ~C_0084A2C0() {}
};
class E { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(const CO_000DCC90_000D2760& s); char pad[0x110]; void* p114; };
extern "C" {
E* func_00164070(void* p);
UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
s32 func_00167510(void* a, s32* b, f32* c, s32 d);
f32 func_00167660(s32 a);
void func_00183380(E* e, const C_0084A2C0& v);
void func_0016E880(E* e, C_0084A2C0* v);
C_0084A2C0 func_00183720(E* e);
f32 func_001F93A0(C_0084A2C0* v);
C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
void func_001F92E0(C_0084A2C0* a, const C_0084A2C0& b);
C_0084A2C0 func_001F93C0(C_0084A2C0* v);
C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
void func_00183320(E* e, C_0084A2C0* v);
void func_001859B0(E* e, C_0084A2C0* v);
}
extern char D_007B7400[];
extern char* D_00870F48;
extern f32 D_00872ED4;
extern f32 D_00870F4C;
extern "C" s32 func_001B6BC0(void* self) {
    E* e = func_00164070(self);
    e->s35(CO_000DCC90_000D2760(D_007B7400));
    func_00163F10(self, CO_000DCC90_000D2760(D_00870F48), 0.0f);
    s32 a;
    f32 b;
    f32 f;
    if (func_00167510(e->p114, &a, &b, 0xDE)) {
        f = b * func_00167660(a);
    } else {
        f = D_00872ED4;
    }
    func_00183380(e, C_0084A2C0(0.0f, f, 0.0f));
    C_0084A2C0 v;
    func_0016E880(e, &v);
    C_0084A2C0 w = func_00183720(e);
    f32 len = func_001F93A0(&w);
    func_001F92E0(&w, func_0016F6D0(v, D_00870F4C));
    if (len > 0.01f) {
        func_000DB420(w, func_0016F6D0(func_001F93C0(&w), len));
    } else {
        func_000DB420(w, func_0016F6D0(func_001F93C0(&v), len));
    }
    func_00183320(e, &w);
    func_001859B0(e, &w);
    return 0;
}
