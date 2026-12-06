#include "common.h"
struct C_0086D520 {
    long use_count_;
    long weak_count_;
    C_0086D520() : use_count_(1), weak_count_(1) {}
    virtual ~C_0086D520() {}
};
struct C_0086D720 {
    virtual ~C_0086D720() {}
};
struct C_0086D710 : C_0086D720 {
};
extern "C" {
void func_000D15C0(const C_0086D720& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct C_0086D618 {
    u32 unk0[3];
    C_0086D618(const C_0086D618& in);
    virtual ~C_0086D618() {}
};
extern "C" void func_001F9760(C_0086D618* out, const C_0086D618* in);
inline C_0086D618::C_0086D618(const C_0086D618& in) {
    func_001F9760(this, &in);
}
struct CC_0098BE40 {
    u32 unk0[3];
    CC_0098BE40(s32 a, C_0086D618 v);
    virtual ~CC_0098BE40();
    u8 tail[0x40 - 0x10];
};
struct C_0086D690 : C_0086D520 {
    CC_0098BE40* px_;
    C_0086D690(CC_0098BE40* p) : px_(p) {}
    virtual ~C_0086D690();
};
extern "C" void func_0098B880(void* pn, CC_0098BE40* p, CC_0098BE40* q);
struct UnkSharedCount {
    C_0086D520* pi_;
    UnkSharedCount(CC_0098BE40* p) : pi_(0) {
        pi_ = new C_0086D690(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0086D710());
        }
    }
};
struct UnkSharedPtr {
    CC_0098BE40* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_0098BE40* p) : px(p), pn(p) { func_0098B880(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0098BC60(const s32& a, const C_0086D618& v) {
    HeapStack_Push(2);
    CC_0098BE40* p = new CC_0098BE40(a, v);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
