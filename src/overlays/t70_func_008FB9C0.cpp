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
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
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
struct UnkObjD {};
struct UnkSharedPtrD {
    UnkObjD* px;
    UnkSharedCount pn;
};
struct CO_008D36D0_008D3660 { u32 unk0, unk4, unk8; CO_008D36D0_008D3660(void* s); ~CO_008D36D0_008D3660(); };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(void* s); ~CO_008D2510_008D3660(); };
struct Msg8FB9C0 { s32 f0; u8 pad4[0xC]; s32 f10; u8 pad14[0x1C]; u8 v30[0x10]; };
extern "C" {
extern void* const D_0093FB20[];
extern void* const D_0093FB30[];
extern void* const D_0093FB48[];
extern u8 D_00940CD0[];
extern s32 D_008731BC;
extern void* D_00872F48;
void* func_00164120(void* p);
s32 func_00278A50(void* p);
void func_00278A90(void* p);
s32 func_00278870(void* p, f32 f);
s32 func_002A66B0(s32 a, s32 b);
s32 func_002A6730(s32 a, s32 b);
UnkSharedPtrD func_008FF910(void* v);
s32 func_0010BB70(void* p);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
void func_008F31C0(void* p, s32 a);
void func_008F26C0(void* p, s32 a, void* v);
void func_008F2EB0(void* p, s32 a);
void func_008F28B0(void* p);
s32 func_008F25D0(void* p, s32 a);
UnkSharedPtr func_001620C0(void* sm, const CO_008D2510_008D3660& s, f32 t);
UnkSharedPtrD func_008D2790(const s32& a);
UnkSharedPtrD Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(const s32& a, const s32& b, const s32& c);
s32 func_001ED790(void* p, s32 a, s32 b);
}
static inline void SetMotion(u8* p, void* name) {
    func_001620C0(p + 0xC38, CO_008D2510_008D3660(name), 0.0f);
}
extern "C" s32 func_008FB9C0(u8* p, Msg8FB9C0* msg) {
    CO_008D36D0_008D3660 s(func_00164120(p + 0xC38));
    if (!func_00278A50(p)) return 0;
    if (func_002A66B0(msg->f10, D_008731BC)) {
        if (*(s32*)(p + 0xAC0) != 0 && *(s32*)(p + 0xC98) != 0) {
            if (*(s32*)(*(u8**)(p + 0xBD0) + 0x9AC) == 0) {
                InvokeTargetByIdWithFileLine(p + 0x20, D_00940CD0, 0x194, func_0010BB70(p + 0x20), func_008FF910(msg->v30));
            }
            if (func_002A6730(4, msg->f10)) {
                func_00278870(p, 1.0f);
                func_008F31C0(p, 0);
                func_008F26C0(p, 4, msg->v30);
                *(s32*)(p + 0xAC8) = 1;
                SetMotion(p, D_0093FB30[0]);
            } else {
                func_008F2EB0(p, 2);
                SetMotion(p, D_0093FB20[0]);
                s32 one = 1;
                InvokeTargetByIdWithFileLine(p + 0x20, D_00940CD0, 0x1A8, msg->f0, func_008D2790(one));
                return 0;
            }
        } else {
            func_00278A90(p);
            if (!func_00278870(p, 1.0f)) {
                func_008F28B0(p);
                if (func_008F25D0(p, msg->f10)) {
                    func_008F31C0(p, 0);
                    func_008F26C0(p, msg->f10, msg->v30);
                    *(s32*)(p + 0xAC8) = 1;
                    SetMotion(p, D_0093FB30[0]);
                } else {
                    func_008F31C0(p, 2);
                    *(s32*)(p + 0xAC8) = 0;
                    SetMotion(p, D_0093FB48[0]);
                }
            }
        }
        {
            s32 one = 1;
            InvokeTargetByIdWithFileLine(p + 0x20, D_00940CD0, 0x1D9, msg->f0, func_008D2790(one));
        }
        if (func_001ED790(D_00872F48, 0, 0)) {
            s32 a = *(s32*)(p + 0x9B8);
            s32 b = *(s32*)(p + 0x9BC);
            s32 c = 1;
            InvokeTargetByIdWithFileLine(p + 0x20, D_00940CD0, 0x1E8, msg->f0, Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(a, b, c));
        }
    }
    return 1;
}
