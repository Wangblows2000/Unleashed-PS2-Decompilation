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
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_0093CC60[];
extern "C" Idx D_008731DC;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008D38C0;
extern "C" void func_008D3890(CC_008D38C0* b);
extern "C" void func_008D24C0(CC_008D38C0* b, Idx n, s32 v);
struct CC_008D38C0 {
    u64 w[2];
    CC_008D38C0();
    void set(const Idx& n) {
        if ((unsigned long)n.v >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_0093CC60);
            func_0067B560();
        }
        func_008D24C0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008D38C0 make(Idx k) {
    Idx a[1];
    a[0] = k;
    CC_008D38C0 t;
    func_008D3890(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct CO_008D36D0_008D3660 { u32 unk0, unk4, unk8; CO_008D36D0_008D3660(void* s); ~CO_008D36D0_008D3660(); };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(void* s); ~CO_008D2510_008D3660(); };
struct Msg907BB0 { s32 f0; u8 pad4[0xC]; s32 f10; u8 pad14[0x1C]; u8 v30[0x10]; };
extern "C" {
extern void* const D_0093FB20[];
extern void* const D_0093FB30[];
extern void* const D_0093FB48[];
extern u8 D_00942B40[];
extern void* const D_0093FAE0[];
extern void* D_008731BC;
extern void* D_00872F48;
void* func_00164120(void* p);
s32 func_008D33A0(CO_008D36D0_008D3660* s, void* k);
s32 func_008F2460(void* p);
UnkSharedPtrD Message_MsgShieldIsSparking_MakeSharedPtr_ENM_DAY(s32& r);
UnkSharedPtrD Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(const u32& m, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F9D00(void* p);
CVector_ENM_DAY func_001F9C80(void* p);
u32 func_002A61B0(void* a, const CC_008D38C0& b);
s32 func_00278A50(void* p);
void func_00278A90(void* p);
s32 func_00278870(void* p, f32 f);
s32 func_002A66B0(s32 a, void* b);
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
static inline u32 GetMask() {
    Idx k = D_008731DC;
    CC_008D38C0 m;
    m = make(k);
    return func_002A61B0(D_008731BC, m);
}
extern "C" s32 func_00907BB0(u8* p, Msg907BB0* msg) {
    CO_008D36D0_008D3660 s(func_00164120(p + 0xC38));
#define dmg D_0093FB20[0]
    if (!func_008D33A0(&s, dmg) || !(u8)func_00278A50(p)) return 0;
    if (func_002A66B0(msg->f10, D_008731BC)) {
        s32 flag;
        if (*(s32*)(p + 0xAC0) != 0) {
            s32 r = 0;
            InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x156, func_008F2460(p), Message_MsgShieldIsSparking_MakeSharedPtr_ENM_DAY(r));
            if (r != 0) {
                u32 mask = GetMask();
                CVector_ENM_DAY a = func_001F9D00(p + 0x4D0);
                CVector_ENM_DAY b = func_001F9C80(p + 0x4D0);
                InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x160, msg->f0, Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(mask, a, b));
                SetMotion(p, D_0093FAE0[0]);
                flag = 0;
            } else {
                InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x168, func_0010BB70(p + 0x20), func_008FF910(msg->v30));
                SetMotion(p, dmg);
                flag = 1;
            }
        } else {
            if (*(s32*)(p + 0xAB8) != 0) {
                InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x171, func_0010BB70(p + 0x20), func_008FF910(msg->v30));
            }
            func_00278A90(p);
            func_00278870(p, 1.0f);
            func_008F28B0(p);
            if (func_008F25D0(p, msg->f10)) {
                func_008F31C0(p, 0);
                func_008F26C0(p, msg->f10, msg->v30);
                *(s32*)(p + 0xAC8) = 1;
                SetMotion(p, D_0093FB30[0]);
                flag = 1;
            } else {
                func_008F31C0(p, 2);
                *(s32*)(p + 0xAC8) = 0;
                SetMotion(p, D_0093FB48[0]);
                flag = 1;
            }
        }
        if (flag) {
        {
            s32 one = 1;
            InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x18F, msg->f0, func_008D2790(one));
        }
        if (func_001ED790(D_00872F48, 0, 0)) {
            s32 a = *(s32*)(p + 0x9B8);
            s32 b = *(s32*)(p + 0x9BC);
            s32 c = 1;
            InvokeTargetByIdWithFileLine(p + 0x20, D_00942B40, 0x19D, msg->f0, Message_MsgActionChain_ENM_DAY_MakeSharedPtr_ENM_DAY(a, b, c));
        }
        return 1;
        }
    }
    return 0;
}
