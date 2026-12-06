#include "common.h"
#ifndef DEF_W2_SP_NEW_HEAP_COMMON
#define DEF_W2_SP_NEW_HEAP_COMMON
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
#endif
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
struct C_00857758 : C_0084A640 {
    u32 f10;
    u32 f14;
    C_00857758(u32 a) : f10(a), f14(0) {}
    virtual ~C_00857758();
};
struct C_00857740 : C_0084A720 {
    C_00857758* px_;
    C_00857740(C_00857758* p) : px_(p) {}
    virtual ~C_00857740();
};
extern "C" void func_000E9D30(void* pn, C_00857758* p, C_00857758* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00857758* p) : pi_(0) {
        pi_ = new C_00857740(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00857758* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00857758* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_003F0F60(const u32& a) {
    HeapStack_Push(2);
    C_00857758* p = new C_00857758(a);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
