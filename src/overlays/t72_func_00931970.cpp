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
extern u8 D_0097CB70[];
extern u8 D_0097CB00[];
extern u8 D_0097CB30[];
u8 func_00278A50(void* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
u8 func_009228F0(void* p, f32 f);
u8 func_00922C40(void* p, f32 f);
void func_00931600(void* p, void* q);
s32 func_002A6730(s32 a, s32 b);
void func_00922D30(void* p, s32 a, s32 b, s32 c);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
}
extern "C" s32 func_00931970(u8* self, u8* p) {
    if (*(s32*)(self + 0xDAC) == 0 || *(s32*)(self + 0xD64) == 0 || *(s32*)(self + 0xD68) == 0 ||
        *(s32*)(self + 0xD60) == 0) return 0;
    if (!func_00278A50(self) && *(s32*)(self + 0xD78) != 0) return 0;
    if (*(s32*)(self + 0xDA0) == 0) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097CB70, 0x2A1, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00406070(self + 0xA98, info.h.aC) != 0) return 0;
    *(Info*)(self + 0xA50) = info;
    if (func_00278A50(self) && *(s32*)(self + 0xD84) == 0 && func_002A6730(0xB, *(s32*)(p + 0x10))) {
        if (*(u8*)(self + 0xFF0) == 0xB) return 0;
        func_00922D30(self, 0xE33AE, 0, -1);
        *(u8*)(self + 0xFF0) = 0xB;
        *(s32*)(self + 0xA54) = 5;
        *(s32*)(self + 0xC8) = 0;
        func_00931600(self, D_0097CB00);
        return 1;
    }
    *(u8*)(self + 0xFF0) = 0;
    if (func_00278A50(self) && *(s32*)(self + 0xD84) == 0 && *(s32*)(self + 0xD9C) != 0 && info.h.b2 != 2) {
        if (func_00922C40(self, info.h.b1 ? *(f32*)(self + 0xD4C) : *(f32*)(self + 0xD44))) {
            *(s32*)(self + 0xDA0) = 0;
            *(s32*)(self + 0xD34) = 1;
            func_00931600(self, D_0097CB30);
            return 0;
        }
    }
    f32 f = (f32)info.h.a8;
    func_008D0250(self + 0xD00, p + 0x20);
    func_008D0250(self + 0xD10, p + 0x30);
    if (*(s32*)(self + 0xD84) != 0 || *(s32*)(self + 0xD88) != 0) {
        func_009228F0(self, f);
    } else {
        func_009228F0(self, f);
        func_00931600(self, D_0097CB00);
    }
    s32 ka = 1;
    s32 kc = 1;
    u8 kb = func_00278A50(self);
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097CB70, 0x2EC, *(s32*)p, func_008D6C20(ka, kb, kc));
    return 1;
}
