#include "common.h"
struct C_0086C1C0 {
    long use_count_;
    long weak_count_;
    C_0086C1C0() : use_count_(1), weak_count_(1) {}
    virtual ~C_0086C1C0() {}
};
struct C_0086C520 {
    virtual ~C_0086C520() {}
};
struct C_0086C510 : C_0086C520 {
};
extern "C" {
void func_000D15C0(const C_0086C520& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct C_0086C190 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_0086C190() { unk0 = 0; }
    virtual ~C_0086C190();
};
struct C_0086C558 : C_0086C190 {
    C_0086C558() {}
    virtual ~C_0086C558();
};
struct C_0086C4F8 : C_0086C558 {
    u32 unk10;
    u8 unk14;
    u8 unk15;
    C_0086C4F8(u32 a) : unk10(a), unk14(1), unk15(1) {}
    virtual ~C_0086C4F8();
};
struct C_0086C4E0 : C_0086C1C0 {
    C_0086C4F8* px_;
    C_0086C4E0(C_0086C4F8* p) : px_(p) {}
    virtual ~C_0086C4E0();
};
extern "C" void func_0098D640(void* pn, C_0086C4F8* p, C_0086C4F8* q);
struct UnkSharedCount {
    C_0086C1C0* pi_;
    UnkSharedCount(C_0086C4F8* p) : pi_(0) {
        pi_ = new C_0086C4E0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0086C510());
        }
    }
};
struct UnkSharedPtr {
    C_0086C4F8* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_0086C4F8* p) : px(p), pn(p) { func_0098D640(&pn, p, p); }
};
extern "C" UnkSharedPtr func_0098D6E0(u32 a) {
    HeapStack_Push(2);
    C_0086C4F8* p = new C_0086C4F8(a);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
