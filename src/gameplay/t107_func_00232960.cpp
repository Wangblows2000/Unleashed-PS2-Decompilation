#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
void* func_000D6BD0(unsigned int n);
void func_001F9760(void* d, const void* s);
}
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
} __attribute__((aligned(16)));
struct C_0084A630 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_0084A630() { unk0 = 0; }
    virtual ~C_0084A630();
};
struct C_0084A640 : C_0084A630 {
    C_0084A640() {}
    virtual ~C_0084A640();
};
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    char b[0x40];
    M40(const M40& o) { func_001FA490(this, &o); }
};
struct SPc {
    void* px;
    C_0084A720* pi;
    SPc(const SPc& o) : px(o.px), pi(o.pi) { if (pi != 0) ++pi->use_count_; }
};
struct Trip { u8 a; f32 b; u8 c; f32 d; u8 e; f32 f; Trip(const Trip& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f) {} };
struct C_00850B18 : C_0084A640 {
    SPc sp;
    u32 x18;
    u32 x1C;
    M40 m;
    Trip t;
    u32 x78;
    u8 p7C[4];
    C_00850B18(const SPc& a, u32 b, u32 c, M40 d, const Trip& e, u32 f)
        : sp(a), x18(b), x1C(c), m(d), t(e), x78(f) {}
    virtual ~C_00850B18();
};
struct C_00850B00 : C_0084A720 {
    C_00850B18* px_;
    C_00850B00(C_00850B18* p) : px_(p) {}
    virtual ~C_00850B00();
};
extern "C" void func_000E9D30(void* pn, C_00850B18* p, C_00850B18* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00850B18* p) : pi_(0) {
        pi_ = new C_00850B00(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00850B18* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00850B18* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_00232960(const SPc& a, const u32& b, const u32& c, const M40& d, const Trip& e, const u32& f) {
    HeapStack_Push(2);
    C_00850B18* o = new C_00850B18(a, b, c, d, e, f);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
