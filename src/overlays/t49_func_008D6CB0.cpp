#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
struct T49Obj008D6CB0 { u32 unk0; };
struct T49Sp008D6CB0 { T49Obj008D6CB0* px; UnkSharedCount pn; };
struct T49SpB008D6CB0 {
    void* px;
    UnkSharedCount pn;
    T49SpB008D6CB0(const T49Sp008D6CB0& r) : px(r.px), pn(r.pn) {}
};
struct T49Msg008D6CB0 { void* unk0; u8 pad4[0xC]; void* unk10; };
struct Mgr1_008D6CB0 { u8 on; u8 pad[3]; void* impl; };
struct T49Self008D6CB0 {
    u8 pad0[0x20];
    u8 sub20[0x10];
    u8 pad30[0x9C0 - 0x30];
    s32 unk9C0;
    s32 unk9C4;
    u8 pad9C8[0xA18 - 0x9C8];
    s32 unkA18;
    u8 padA1C[0xA3C - 0xA1C];
    s32 unkA3C;
    u8 padA40[0xAE8 - 0xA40];
    s32 unkAE8;
    s32 unkAEC;
    u8 padAF0[0xAFC - 0xAF0];
    s32 unkAFC;
};
extern "C" void* D_008731BC;
extern "C" void* D_00872F48;
extern "C" u8 D_0093CCD0[];
extern "C" Mgr1_008D6CB0* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948430[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void func_002C5000(void* m, s32 id, s32 a, s32 b);
extern "C" s32 func_002A66B0(void* a, void* b);
extern "C" s32 func_00278870(T49Self008D6CB0* self, f32 t);
extern "C" void func_008D7590(T49Self008D6CB0* self, s32 s);
extern "C" void func_00278A90(T49Self008D6CB0* self);
extern "C" T49Sp008D6CB0 func_008D2790(const s32& a);
extern "C" T49Sp008D6CB0 Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(const s32& a, const s32& b, const s32& c);
extern "C" s32 func_001ED790(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T49SpB008D6CB0 sp);
inline Mgr1_008D6CB0* GetMgr1_008D6CB0() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948430);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1_008D6CB0*)D_009481A0;
    }
    return D_00873264;
}
extern "C" s32 func_008D6CB0(T49Self008D6CB0* self, T49Msg008D6CB0* msg) {
    if (self->unkA18 == 0 || self->unkAEC == 0) return 0;
    if (func_002A66B0(msg->unk10, D_008731BC)) {
        s32 h = self->unkAFC;
        if (h >= 0) {
            Mgr1_008D6CB0* m = GetMgr1_008D6CB0();
            if (m && m->on && m->impl) func_002C5000(m->impl, h, 0x12CAE, -1);
        }
        if (func_00278870(self, 1.0f)) {
            if (self->unkA3C == 1) self->unkAE8 = 1;
            func_008D7590(self, 5);
        } else {
            func_008D7590(self, 6);
        }
        self->unkA18 = 0;
        func_00278A90(self);
    }
    {
        s32 one = 1;
        InvokeTargetByIdWithFileLine(self->sub20, D_0093CCD0, 0x2BE, msg->unk0, func_008D2790(one));
    }
    if (func_001ED790(D_00872F48, 0, 0)) {
        s32 a = self->unk9C0;
        s32 b = self->unk9C4;
        s32 c = 1;
        InvokeTargetByIdWithFileLine(self->sub20, D_0093CCD0, 0x2CA, msg->unk0, Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(a, b, c));
    }
    return 1;
}
