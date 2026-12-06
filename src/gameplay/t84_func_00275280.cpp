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
struct C_0084A600 : C_0084A630 {
    C_0084A600() {}
    virtual ~C_0084A600();
};
struct T84Mat {
    u8 b[0x40];
    T84Mat(const T84Mat& o);
};
extern "C" void func_001FA490(T84Mat* d, const T84Mat* s);
inline T84Mat::T84Mat(const T84Mat& o) { func_001FA490(this, &o); }
extern "C" const T84Mat D_007C2DE0;
struct C_00851B18 : C_0084A600 {
    u32 f10;
    u8 p14[0xC];
    T84Mat m20;
    u32 f60;
    u8 p64[0xC];
    C_00851B18() : f10(0), m20(D_007C2DE0), f60(0) {}
    virtual ~C_00851B18();
};
struct C_00851B00 : C_0084A720 {
    C_00851B18* px_;
    C_00851B00(C_00851B18* p) : px_(p) {}
    virtual ~C_00851B00();
};
extern "C" void func_000E9D30(void* pn, C_00851B18* p, C_00851B18* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00851B18* p) : pi_(0) {
        pi_ = new C_00851B00(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00851B18* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00851B18* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_00275280() {
    HeapStack_Push(2);
    C_00851B18* p = new C_00851B18();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
