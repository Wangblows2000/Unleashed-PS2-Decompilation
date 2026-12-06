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
}
void* operator new(unsigned int n) { return func_000D6BD0(n); }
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
struct C_008520F8 : C_0084A600 {
    u8 unk10;
    u32 unk14;
    C_008520F8() : unk10(0), unk14(0) {}
    virtual ~C_008520F8();
};
struct C_008520E0 : C_0084A720 {
    C_008520F8* px_;
    C_008520E0(C_008520F8* p) : px_(p) {}
    virtual ~C_008520E0();
};
extern "C" void func_000E9D30(void* pn, C_008520F8* p, C_008520F8* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_008520F8* p) : pi_(0) {
        pi_ = new C_008520E0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_008520F8* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_008520F8* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0029A370() {
    HeapStack_Push(2);
    C_008520F8* p = new C_008520F8();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
