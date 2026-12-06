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
extern u8 D_00980C90[];
extern u8 D_00980C00[];
u8 func_00278A50(void* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
u8 func_00278870(void* p, f32 f);
void func_0095E930(void* p, void* q);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
}
extern "C" s32 func_0095FEA0(u8* self, u8* p) {
    if (*(s32*)(self + 0xA34) == 0 || *(s32*)(self + 0xA2C) == 0 || *(s32*)(self + 0xA48) == 0) return 0;
    if (!func_00278A50(self) && *(s32*)(self + 0xA24) != 0) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_00980C90, 0x4BA, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00406070(self + 0xC14, info.h.aC) != 0) return 0;
    *(Info*)(self + 0xCB0) = info;
    f32 f = (f32)info.h.a8;
    func_008D0250(self + 0xAC0, p + 0x20);
    func_008D0250(self + 0xAD0, p + 0x30);
    *(u32*)(self + 0xA40) = func_00278A50(self);
    if (*(s32*)(self + 0xA30) != 0 || *(s32*)(self + 0xA44) != 0) {
        func_00278870(self, (f32)*(s32*)(p + 0x14));
    } else {
        func_00278870(self, f);
        func_0095E930(self, D_00980C00);
    }
    s32 ka = 1;
    s32 kc = 1;
    u8 kb = func_00278A50(self);
    InvokeTargetByIdWithFileLine(self + 0x20, D_00980C90, 0x4E6, *(s32*)p, func_008D6C20(ka, kb, kc));
    return 1;
}
