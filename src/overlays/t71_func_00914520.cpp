#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" CVector_ENM_NIGH func_008D0250(void* d, const void* s);
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) add(); }
    void add() { ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SP {
    void* px;
    SC pn;
    SP(const SPD& r) : px(r.px), pn(r.pn) {}
};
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
extern "C" {
extern u8 D_009790C0[];
extern u8 D_00978FA0[];
extern u8 D_00978FB0[];
extern u8 D_00978FB8[];
extern void* D_00872F48;
u8 func_00278A50(void* p);
u8 func_00278870(void* p, f32 f);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
u8* func_002EEFB0();
void func_009122B0(void* o, void* p);
s32 func_0039CC40(void* p);
s32 func_001ED750(void* p, s32 a, s32 b);
void func_00913ED0(void* p);
}
static inline bool Ne(s32 a, s32 b) { return a != b; }
extern "C" s32 func_00914520(u8* self, u8* p) {
    if (*(s32*)(self + 0x117C) == 0 || !func_00278A50(self) || *(s32*)(self + 0x1140) == 0 || *(s32*)(self + 0x1144) == 0) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_009790C0, 0x75C, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00406070(self + 0xD08, info.h.aC) != 0) return 0;
    *(Info*)(self + 0xA80) = info;
    f32 f = (f32)info.h.a8;
    func_008D0250(self + 0x10D0, p + 0x20);
    func_008D0250(self + 0x10E0, p + 0x30);
    *(u32*)(self + 0x1158) = func_00278A50(self);
    if (*(f32*)(self + 0x112C) < *(f32*)(func_002EEFB0() + 0x18)) {
        *(s32*)(self + 0x110C) += 1;
    } else {
        *(s32*)(self + 0x110C) = 0;
    }
    *(f32*)(self + 0x112C) = 0.0f;
    s32 ok = func_00278870(self, f);
    if (ok) {
        if (*(s32*)(self + 0x110C) >= *(s32*)(func_002EEFB0() + 0x30)) {
            if (*(s32*)(self + 0xCFC) != 8) {
                *(s32*)(self + 0x1108) = 3;
                func_009122B0(self, D_00978FA0);
            }
        } else if (func_0039CC40(*(void**)(self + 0x594)) != 3) {
            if (Ne(func_001ED750(D_00872F48, 0, 0), *(s32*)p) || *(s8*)(self + 0xA90) != 0) {
                func_009122B0(self, D_00978FB0);
            }
        }
    } else {
        func_00913ED0(self);
        func_009122B0(self, D_00978FB8);
    }
    s32 ka = 1;
    s32 kc = 1;
    u8 kb = func_00278A50(self);
    InvokeTargetByIdWithFileLine(self + 0x20, D_009790C0, 0x7A2, *(s32*)p, func_008D6C20(ka, kb, kc));
    return 1;
}
