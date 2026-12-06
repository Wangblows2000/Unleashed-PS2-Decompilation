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
struct C_00851B48 : C_0084A600 {
    u32 unk10;
    u32 unk14;
    C_00851B48() : unk10(0), unk14(1) {}
    virtual ~C_00851B48();
};
struct C_00851B30 : C_0084A720 {
    C_00851B48* px_;
    C_00851B30(C_00851B48* p) : px_(p) {}
    virtual ~C_00851B30();
};
extern "C" void func_000E9D30(void* pn, C_00851B48* p, C_00851B48* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00851B48* p) : pi_(0) {
        pi_ = new C_00851B30(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_00851B48* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00851B48* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_002750F0() {
    HeapStack_Push(2);
    C_00851B48* p = new C_00851B48();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
