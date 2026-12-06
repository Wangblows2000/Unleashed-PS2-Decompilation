#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) ++pi_->use_count_;
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
struct G { u8 pad[0x164]; s32 n164; u8 pad2[0x17C - 0x168]; s32 n17C; };
extern G* D_00872F48;
extern void* D_008735EC;
extern void* D_00873260;
extern "C" u8 D_007C8408[], D_007C8410[], D_007C83F0[];
extern "C" {
void func_002676B0(void* p, s32 a, void* self);
s32 func_0024FD10();
void func_002C1FC0(void* p, s32 a, s32 b);
void func_00403A50(void* p, s32 a, s32 b, s32 c);
s32 func_0037A6B0(void* self);
s32 func_0038A820(s32 a);
void func_002C5C30(s32 id, s32 a, s32 b, s32 c);
UnkSharedPtr Message_MsgPlayCSD_MakeSharedPtr(void* a, void* b);
void InvokeTargetByIdWithFileLine(void* p, void* s, s32 a, s32 b, UnkSharedPtr sp);
}
extern "C" void func_0024EDA0(u8* self) {
    if (self[0xAA5] == 1) return;
    if (*(s32*)(self + 0xA54) == 0x1B) return;
    if (*(f32*)(self + 0x3A4) <= 1.0f) return;
    func_002676B0(self + 0xA50, 0x1B, self);
    if (!func_0024FD10()) {
        if (D_00872F48->n164 < 2) {
            func_002C1FC0(D_00873260, 0x5A, 0);
        } else {
            func_00403A50(D_008735EC, 0, 1, -1);
        }
    }
    if (func_0037A6B0(self)) {
        if (func_0038A820(0)) {
            func_002C5C30(0xD3FA9, 0x10, 1, 0);
        } else {
            func_002C5C30(0xD3FA9, 0, 0, 0);
        }
    }
    self[0x393] = 1;
    *(s32*)(self + 0x2704) = 0;
    UnkSharedPtr t = Message_MsgPlayCSD_MakeSharedPtr(D_007C8408, D_007C8410);
    InvokeTargetByIdWithFileLine(self + 0x20, D_007C83F0, 0x1A2F, D_00872F48->n17C, t);
}
