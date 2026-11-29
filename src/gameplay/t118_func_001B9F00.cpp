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
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0&);
    virtual ~C_0084A2C0() {}
};
class E { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(int n); virtual void s37(int n, f32 f); char pad[0x110]; void* p114; };
extern "C" {
E* func_00164070(void* p);
s32 func_00182E50(E* e);
void func_002D62C0(void* p, int n);
s32 func_00191D50(E* e, int n);
void func_00191D70(E* e);
UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
s32 func_00167510(void* a, s32* b, f32* c, s32 d);
f32 func_00167660(s32 a);
C_0084A2C0 func_001842C0(E* e);
f32 func_0017F480(E* e);
C_0084A2C0 func_00183250(E* e);
void func_00183560(E* e, const C_0084A2C0& v);
}
extern char* D_00870F80;
extern f32 D_00872EE4;
static inline f32 fmin2(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 param(E* e, s32 id, s32* a, f32* b) {
    if (func_00167510(e->p114, a, b, id)) return *b * func_00167660(*a);
    return D_00872EE4;
}
extern "C" void func_001B9F00(void* self) {
    E* e = func_00164070(self);
    if (func_00182E50(e)) {
        e->s37(0xB, 0.0f);
        e->s36(0xC);
        func_002D62C0((char*)e + 0x3FC, 2);
        if (func_00191D50(e, 0x10)) func_00191D70(e);
        func_00163F10(self, CO_000DCC90_000D2760(D_00870F80), 0.0f);
        return;
    }
    s32 a;
    f32 b;
    f32 k = -param(e, 0xE1, &a, &b);
    bool down = func_001842C0(e).y < k;
    if (down) {
        s32 a2;
        f32 b2;
        f32 h = (func_001842C0(e).y - k) * (func_001842C0(e).y - k) * param(e, 0xE0, &a2, &b2) * func_0017F480(e);
        h = fmin2(h, -func_00183250(e).y);
        C_0084A2C0 v(0.0f, h, 0.0f);
        func_00183560(e, v);
    }
}
