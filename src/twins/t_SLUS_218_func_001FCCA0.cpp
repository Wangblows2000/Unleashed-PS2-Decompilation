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
extern "C" void func_000F98C0(void* d, const void* s);
extern "C" void func_000D6BF0(void* p);
struct Str {
    u32 w0;
    u32 sz;
    char* data;
    Str(const void* s) { func_000F98C0(this, s); }
    ~Str() { if (w0 & 1) func_000D6BF0(data); }
};
struct CC_001FCEF0 {
    char pad[0xC];
    virtual ~CC_001FCEF0();
    char pad2[0x28 - 0x10];
    CC_001FCEF0(const Str& a, const Str& b);
};
struct C_0084F5B0 : C_0084A720 {
    CC_001FCEF0* px_;
    C_0084F5B0(CC_001FCEF0* p) : px_(p) {}
    virtual ~C_0084F5B0();
};
extern "C" void func_000E9D30(void* pn, CC_001FCEF0* p, CC_001FCEF0* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(CC_001FCEF0* p) : pi_(0) {
        pi_ = new C_0084F5B0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    CC_001FCEF0* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_001FCEF0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_001FCCA0(const void* a, const void* b) {
    HeapStack_Push(2);
    CC_001FCEF0* p = new CC_001FCEF0(Str(a), Str(b));
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
