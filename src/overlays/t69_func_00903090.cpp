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
struct T69Obj { u32 unk0; };
struct T69Sp { T69Obj* px; UnkSharedCount pn; };
struct T69SpB {
    void* px;
    UnkSharedCount pn;
    T69SpB(const T69Sp& r) : px(r.px), pn(r.pn) {}
};
struct Msg903090 { void* unk0; u8 pad4[0xC]; void* unk10; u8 pad14[0x1C]; u8 unk30[4]; };
struct Self903090 {
    u8 pad0[0x20];
    u8 sub20[0x10];
    u8 pad30[0x9B8 - 0x30];
    s32 unk9B8;
    s32 unk9BC;
    u8 pad9C0[0xAC0 - 0x9C0];
    s32 unkAC0;
    u8 padAC4[4];
    s32 unkAC8;
    u8 padACC[0xC38 - 0xACC];
    u8 unkC38[4];
};
extern "C" void func_008D36D0(void* t, void* s);
extern "C" void func_008D2510(void* t, void* s);
extern "C" void func_008D3660(void* t, s32 f);
struct Name903090 {
    u32 unk0, unk4, unk8;
    Name903090(void* s, int) { func_008D36D0(this, s); }
    Name903090(void* s) { func_008D2510(this, s); }
    ~Name903090() { func_008D3660(this, -1); }
};
extern "C" void* D_008731BC;
extern "C" void* D_00872F48;
extern "C" void* const D_0093FB10[];
extern "C" void* const D_0093FB30[];
extern "C" void* const D_0093FB48[];
extern "C" u8 D_00941ED0[];
extern "C" void* func_00164120(void* p);
extern "C" s32 func_008D33A0(Name903090* n, void* s);
extern "C" s32 func_00278A50(Self903090* self);
extern "C" s32 func_002A66B0(void* a, void* b);
extern "C" s32 func_00278870(Self903090* self, f32 t);
extern "C" void func_00278A90(Self903090* self);
extern "C" void func_008F28B0(Self903090* self);
extern "C" s32 func_008F25D0(Self903090* self, void* a);
extern "C" void func_008F31C0(Self903090* self, s32 a);
extern "C" void func_008F26C0(Self903090* self, void* a, void* b);
extern "C" UnkSharedPtr func_001620C0(void* p, const Name903090& n, f32 f);
extern "C" T69Sp func_008D2790(const s32& a);
extern "C" T69Sp Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(const s32& a, const s32& b, const s32& c);
extern "C" s32 func_001ED790(void* p, s32 a, s32 b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T69SpB sp);
inline void Play(Self903090* self, void* n) { func_001620C0(self->unkC38, Name903090(n), 0.0f); }
extern "C" s32 func_00903090(Self903090* self, Msg903090* msg) {
    Name903090 st(func_00164120(self->unkC38), 0);
    if (!(u8)func_00278A50(self)) return 0;
    if (func_002A66B0(msg->unk10, D_008731BC)) {
        if (self->unkAC0) {
            Play(self, D_0093FB10[0]);
        } else {
            func_00278A90(self);
            if (!func_00278870(self, 1.0f)) {
                func_008F28B0(self);
                if (func_008F25D0(self, msg->unk10)) {
                    func_008F31C0(self, 0);
                    func_008F26C0(self, msg->unk10, msg->unk30);
                    self->unkAC8 = 1;
                    Play(self, D_0093FB30[0]);
                } else {
                    func_008F31C0(self, 2);
                    self->unkAC8 = 0;
                    Play(self, D_0093FB48[0]);
                }
            }
            {
                s32 one = 1;
                InvokeTargetByIdWithFileLine(self->sub20, D_00941ED0, 0x199, msg->unk0, func_008D2790(one));
            }
            if (func_001ED790(D_00872F48, 0, 0)) {
                s32 a = self->unk9B8;
                s32 b = self->unk9BC;
                s32 c = 1;
                InvokeTargetByIdWithFileLine(self->sub20, D_00941ED0, 0x1A8, msg->unk0, Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(a, b, c));
            }
        }
    }
    return 1;
}
