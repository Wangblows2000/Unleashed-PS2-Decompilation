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
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
struct C_008528A8 : C_0084A600 {
    u32 f10;
    u8 p14[0xC];
    C_0084A2C0 v20;
    C_008528A8() : f10(0) {}
    virtual ~C_008528A8();
};
struct C_00852890 : C_0084A720 {
    C_008528A8* px_;
    C_00852890(C_008528A8* p) : px_(p) {}
    virtual ~C_00852890();
};
extern "C" void func_000E9D30(void* pn, C_008528A8* p, C_008528A8* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_008528A8* p) : pi_(0) {
        pi_ = new C_00852890(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    C_008528A8* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_008528A8* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr func_002AE0F0() {
    HeapStack_Push(2);
    C_008528A8* p = new C_008528A8();
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
