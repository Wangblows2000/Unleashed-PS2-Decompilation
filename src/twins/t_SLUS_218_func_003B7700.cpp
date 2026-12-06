#include "common.h"
#ifndef DEF_W13_SP_NEW_HEAP_COMMON
#define DEF_W13_SP_NEW_HEAP_COMMON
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
struct C_00851578 : C_0084A640 {
    u32 unk10;
    u32 unk14;
    u8 padx[0x18 - 0x18];
    C_00851578(u32 a, u32 b) : unk10(a), unk14(b) {}
    virtual ~C_00851578();
};
struct C_00851560 : C_0084A720 {
    C_00851578* px_;
    C_00851560(C_00851578* p) : px_(p) {}
    virtual ~C_00851560();
};
extern "C" void func_000E9D30(void* pn, C_00851578* p, C_00851578* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00851578* p) : pi_(0) {
        pi_ = new C_00851560(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00851578* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00851578* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_003B7700(const u32& a, const u32& b) {
    HeapStack_Push(2);
    C_00851578* p = new C_00851578(a, b);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
