/* t73: ENM_NIGH 0x008FC2A0, 1496 bytes. Damage message handler of a night enemy: records the hit info and either
 * starts a counter attack (when +0xA71 is clear and +0xD90 set) or plays the damage reaction; replies to the
 * sender. Field roles TENTATIVE. */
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
struct SPD {
    void* px;
    UnkSharedCount pn;
};
struct SP {
    void* px;
    UnkSharedCount pn;
    SP(const SPD& r) : px(r.px), pn(r.pn) {}
};
class CVector_ENM_NIGH;
extern "C" void func_001F94C0(CVector_ENM_NIGH* v);
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct G { u8 p0[0xC]; void* uC; };
extern "C" G* D_0077F760[];
extern "C" u8 D_00975590[];
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008EAFF0;
extern "C" void func_008EAFC0(CC_008EAFF0* b);
extern "C" void func_008EAC30(CC_008EAFF0* b, s32 n, s32 v);
struct CC_008EAFF0 {
    u64 w[2];
    CC_008EAFF0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00975590);
            func_0067B560();
        }
        func_008EAC30(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008EAFF0 make(s32 k) {
    s32 a[1];
    a[0] = k;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_008EAFF0& m);
struct Bits_008FC2A0 : CC_008EAFF0 {
    Bits_008FC2A0(s32 k) { CC_008EAFF0::operator=(make(k)); }
};
inline u32 getmask(s32 k) {
    CC_008EAFF0 m;
    m = make(k);
    return func_002A5FC0(m);
}
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const void* s);
struct F2 { f32 a, b; };
struct InfoH {
    s32 a0, a4, a8, aC;
    s8 b0; u8 b1, b2, b3, b4, b5; s8 b6; u8 b7;
    F2 f18;
};
struct Info {
    InfoH h;
    CVector_ENM_NIGH v;
    Info& operator=(const Info& o) {
        h = o.h;
        func_008D0250(&v, &o.v);
        return *this;
    }
};
struct X_008FC2A0 { u8 b[0x40]; };
struct Owner_008FC2A0 {
    char pad0[0x20];
    char a20[0xA8];
    s32 iC8;
    char padCC[0x520 - 0xCC];
    CVector_ENM_NIGH v520;
    char pad530[0xA60 - 0x530];
    Info iA60;
    char padA90[0xB50 - 0xA90];
    CVector_ENM_NIGH vB50;
    CVector_ENM_NIGH vB60;
    char padB70[0xBC4 - 0xB70];
    s32 iBC4;
    s32 iBC8;
    char padBCC[0xBDC - 0xBCC];
    s32 iBDC;
    char padBE0[0xCF0 - 0xBE0];
    char aCF0[0xA0];
    s32 iD90;
    char padD94[0xD9C - 0xD94];
    char aD9C[0x4];
};
extern "C" {
extern u8 D_00976B40[];
extern const char* const D_00976AB8[];
u8 func_00278A50(Owner_008FC2A0* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
void func_002F7D40(void* a, X_008FC2A0* x, Owner_008FC2A0* o);
CVector_ENM_NIGH func_008DFEF0(Owner_008FC2A0* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const u32& m, const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
s32 func_002A6730(s32 a, s32 b);
void func_008FBD00(Owner_008FC2A0* o, const char* n);
void func_008DFF10(Owner_008FC2A0* o, f32 f);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
}
extern "C" s32 func_008FC2A0(Owner_008FC2A0* self, u8* p) {
    if (!func_00278A50(self) || self->iBC4 == 0 || self->iBC8 == 0) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self->a20, D_00976B40, 0x37A, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00406070(self->aD9C, info.h.aC)) return 0;
    self->iA60 = info;
    if (self->iA60.h.b1 == 0 && self->iD90) {
        X_008FC2A0 x;
        func_002F7D40(self->aCF0, &x, self);
        u32 mask = func_002A5FC0(Bits_008FC2A0(16));
        CVector_ENM_NIGH d = func_008D2A00(func_008DFEF0(self), self->v520);
        func_008D0250(&d, &func_008D29B0(func_001F93C0(d), 3.0f));
        CVector_ENM_NIGH c1(self->v520);
        InvokeTargetByIdWithFileLine(self->a20, D_00976B40, 0x396, *(s32*)p, Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(mask, c1, d));
        return 1;
    }
    f32 f = (f32)info.h.a8;
    func_008D0250(&self->vB50, p + 0x20);
    func_008D0250(&self->vB60, p + 0x30);
    self->iBDC = func_00278A50(self);
    if (func_002A6730(0xB, *(s32*)(p + 0x10))) {
        self->iC8 = 0;
        func_008FBD00(self, D_00976AB8[0]);
    } else {
        func_008DFF10(self, f);
        func_008FBD00(self, D_00976AB8[0]);
    }
    s32 ka = 1;
    s32 kc = 1;
    u8 kb = func_00278A50(self);
    InvokeTargetByIdWithFileLine(self->a20, D_00976B40, 0x3B9, *(s32*)p, func_008D6C20(ka, kb, kc));
    return 1;
}
