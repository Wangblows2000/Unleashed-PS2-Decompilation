#include "common.h"
struct C_0086F030 {
    long use_count_;
    long weak_count_;
    C_0086F030() : use_count_(1), weak_count_(1) {}
    virtual ~C_0086F030() {}
};
struct C_0086F000 {
    virtual ~C_0086F000() {}
};
struct C_0086EFF0 : C_0086F000 {
};
extern "C" {
void func_000D15C0(const C_0086F000& e);
void HeapStack_Push(s32 heap);
void HeapStack_Pop();
}
struct C_0086EFB8 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_0086EFB8() { unk0 = 0; }
    virtual ~C_0086EFB8();
};
struct C_0086EFA8 : C_0086EFB8 {
    C_0086EFA8() {}
    virtual ~C_0086EFA8();
};
extern "C" void func_001F9760(void* self, const void* v);
struct C_0086F090 {
    f32 x;
    f32 y;
    f32 z;
    C_0086F090(const void* v) { func_001F9760(this, v); }
    virtual ~C_0086F090();
};
struct CC_00995FF0 {
    u32 v[3];
    CC_00995FF0(const void* a);
};
struct C_0086F368 : C_0086EFA8 {
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    C_0086F090 unk20;
    C_0086F090 unk30;
    C_0086F090 unk40;
    CC_00995FF0 unk50;
    u32 unk5C;
    C_0086F368(u32 a, u32 a2, const void* b, const void* c, const void* d) : unk10(a), unk14(a2), unk20(b), unk30(c), unk40(b), unk50(d) {
    }
    virtual ~C_0086F368();
};
struct C_0086F350 : C_0086F030 {
    C_0086F368* px_;
    C_0086F350(C_0086F368* p) : px_(p) {}
    virtual ~C_0086F350();
};
extern "C" void func_00985540(void* pn, C_0086F368* p, C_0086F368* q);
struct UnkSharedCount {
    C_0086F030* pi_;
    UnkSharedCount(C_0086F368* p) : pi_(0) {
        pi_ = new C_0086F350(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0086EFF0());
        }
    }
};
struct UnkSharedPtr {
    C_0086F368* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_0086F368* p) : px(p), pn(p) { func_00985540(&pn, p, p); }
};
extern "C" UnkSharedPtr func_009928C0(const u32& a, const u32& a2, const void* b, const void* c, const void* d) {
    HeapStack_Push(2);
    C_0086F368* p = new C_0086F368(a, a2, b, c, d);
    HeapStack_Pop();
    return UnkSharedPtr(p);
}
