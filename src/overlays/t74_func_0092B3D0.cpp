#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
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
extern "C" u32 func_002A5FC0(const CC_008EAFF0& b);
inline u32 getmask(s32 k) {
    CC_008EAFF0 m;
    m = make(k);
    return func_002A5FC0(m);
}
struct MB { CC_008EAFF0 m; MB(s32 k) { m = make(k); } };
struct B92B3D0 { char b[0x40]; };
extern "C" {
extern u8 D_0097BBF0[];
extern u8 D_0097BB60[];
extern u8 D_0097BB90[];
extern u8 D_0097BB98[];
u8 func_00278A50(void* p);
Info CVector_Construct49();
SPD Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const Info& i);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_00406070(void* a, s32 b);
u8 func_009228F0(void* p, f32 f);
u8 func_00922C40(void* p, f32 f);
void func_0092AC70(void* p, void* q);
s32 func_002A6730(s32 a, s32 b);
void func_00922D30(void* p, s32 a, s32 b, s32 c);
SPD func_008D6C20(const s32& a, const u8& b, const s32& c);
struct Prm { char pad[0x5C]; f32 f5C; f32 f60; f32 f64; f32 f68; };
Prm* func_002EF640();
void func_002F37D0(void* p);
void func_002F7D40(void* p, B92B3D0* b, u8* o);
}
extern "C" CVector_ENM_NIGH func_00922820(void* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const u32* m, const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" s32 func_0092B3D0(u8* self, u8* p) {
    if (*(s32*)(self + 0xDAC) == 0 || *(s32*)(self + 0xD64) == 0 || *(s32*)(self + 0xD68) == 0 ||
        *(s32*)(self + 0xD60) == 0) return 0;
    if (!func_00278A50(self) && *(s32*)(self + 0xD78) != 0) return 0;
    if (*(s32*)(self + 0xDA0) == 0) return 0;
    if (*(s32*)(self + 0x1060) == 3) return 0;
    Info info = CVector_Construct49();
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097BBF0, 0x324, *(s32*)p, Message_MsgGetDamageInfo_ENM_NIGH_MakeSharedPtr_ENM_NIGH(info));
    if (func_00278A50(self) && *(s32*)(self + 0xD84) == 0 && *(s32*)(self + 0xD9C) != 0 &&
        func_002A6730(0xB, *(s32*)(p + 0x10))) {
        if (*(u8*)(self + 0x10BC) == 0xB) return 0;
        *(u8*)(self + 0x10BC) = 0xB;
        if (*(s32*)(self + 0x1060) == 2) {
        if (func_00922C40(self, *(f32*)(self + 0x10C4))) {
            *(u8*)(self + 0x10BC) = 0;
            *(s32*)(self + 0xDA0) = 0;
            *(s32*)(self + 0xD34) = 1;
            func_0092AC70(self, D_0097BB90);
            return 0;
        }
        func_00922D30(self, 0xD33AE, 0, -1);
        *(f32*)(self + 0xD44) = func_002EF640()->f5C;
        *(f32*)(self + 0xD48) = func_002EF640()->f60;
        *(f32*)(self + 0xD4C) = func_002EF640()->f64;
        *(f32*)(self + 0x10C4) = func_002EF640()->f68;
        *(s32*)(self + 0x1060) = 0;
        func_0092AC70(self, D_0097BB98);
        return 1;
        }
        *(u8*)(self + 0x10BC) = 0;
        return 0;
    }
    if (func_00406070(self + 0xA98, info.h.aC) != 0) return 0;
    *(Info*)(self + 0xA50) = info;
    if (func_00278A50(self) && *(s32*)(self + 0xD84) == 0 && *(s32*)(self + 0xD9C) != 0) {
        if (func_00922C40(self, *(u8*)(self + 0xA61) ? *(f32*)(self + 0xD4C) : *(f32*)(self + 0xD44))) {
            *(s32*)(self + 0xDA0) = 0;
            if (*(s32*)(self + 0x1060) == 2) {
                *(s32*)(self + 0xD34) = 1;
            } else if (*(s32*)(self + 0x1060) < 2) {
                *(s32*)(self + 0xD34) = 4;
            }
            func_0092AC70(self, D_0097BB90);
            return 0;
        }
    }
    if (*(s32*)(self + 0x1060) >= 2 && *(u8*)(self + 0xA61) != 0) return 0;
    if (*(s32*)(self + 0x1060) >= 2 && *(u8*)(self + 0xA61) == 0) {
        func_002F37D0(self + 0xA94);
        B92B3D0 buf;
        func_002F7D40(self + 0xFD0, &buf, self);
        u32 mask = func_002A5FC0(MB(10).m);
        CVector_ENM_NIGH d = func_008D2A00(func_00922820(self), *(CVector_ENM_NIGH*)(self + 0x520));
        func_008D0250(&d, &func_008D29B0(func_001F93C0(d), 2.0f));
        CVector_ENM_NIGH q(*(CVector_ENM_NIGH*)(self + 0x520));
        InvokeTargetByIdWithFileLine(self + 0x20, D_0097BBF0, 0x37E, *(s32*)p, Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(&mask, q, d));
        return 1;
    }
    f32 f = (f32)info.h.a8;
    func_008D0250(self + 0xD00, p + 0x20);
    func_008D0250(self + 0xD10, p + 0x30);
    if (*(s32*)(self + 0xD84) != 0 || *(s32*)(self + 0xD88) != 0) {
        func_009228F0(self, f);
    } else {
        func_009228F0(self, f);
        func_0092AC70(self, D_0097BB60);
    }
    s32 ka = 1;
    s32 kc = 1;
    u8 kb = func_00278A50(self);
    InvokeTargetByIdWithFileLine(self + 0x20, D_0097BBF0, 0x39E, *(s32*)p, func_008D6C20(ka, kb, kc));
    return 1;
}
