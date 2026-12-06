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
struct A3 {
    u32 a[3];
    A3() { u32* p = a; for (unsigned int i = 0; i < 3; i++) p[i] = 0; }
};
struct C_0084EC38 : C_0084A640 {
    u32 unk10;
    u32 unk14;
    C_0084A2C0 v20;
    C_0084A2C0 v30;
    C_0084A2C0 v40;
    A3 arr;
    C_0084EC38(u32 a, const C_0084A2C0& p, const C_0084A2C0& q, const C_0084A2C0& r)
        : unk10(a), unk14(1), v20(p), v30(q), v40(r) {}
    virtual ~C_0084EC38();
};
struct C_0084EC20 : C_0084A720 {
    C_0084EC38* px_;
    C_0084EC20(C_0084EC38* p) : px_(p) {}
    virtual ~C_0084EC20();
};
extern "C" void func_000E9D30(void* pn, C_0084EC38* p, C_0084EC38* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_0084EC38* p) : pi_(0) {
        pi_ = new C_0084EC20(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_0084EC38* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_0084EC38* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_00256BF0(const u32& a, const C_0084A2C0& p, const C_0084A2C0& q, const C_0084A2C0& r) {
    HeapStack_Push(2);
    C_0084EC38* o = new C_0084EC38(a, p, q, r);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
