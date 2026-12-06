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
struct C_00857B08 : C_0084A640 {
    C_0084A2C0 v10;
    C_0084A2C0 v20;
    f32 f30;
    u8 p34[0xC];
    C_0084A2C0 v40;
    f32 f50;
    u8 b54;
    u32 x58;
    u8 p5C[4];
    C_00857B08(const C_0084A2C0& a, const C_0084A2C0& b, f32 c, const C_0084A2C0& d, f32 e, u8 f, u32 g)
        : v10(a), v20(b), f30(c), v40(d), f50(e), b54(f), x58(g) {}
    virtual ~C_00857B08();
};
struct C_00857AF0 : C_0084A720 {
    C_00857B08* px_;
    C_00857AF0(C_00857B08* p) : px_(p) {}
    virtual ~C_00857AF0();
};
extern "C" void func_000E9D30(void* pn, C_00857B08* p, C_00857B08* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00857B08* p) : pi_(0) {
        pi_ = new C_00857AF0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00857B08* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00857B08* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_00400DB0(const C_0084A2C0& a, const C_0084A2C0& b, const f32& c, const C_0084A2C0& d, const f32& e, const u8& f, const u32& g) {
    HeapStack_Push(2);
    C_00857B08* o = new C_00857B08(a, b, c, d, e, f, g);
    HeapStack_Pop();
    return UnkSharedPtr(o);
}
