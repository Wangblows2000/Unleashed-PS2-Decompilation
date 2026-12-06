#include "common.h"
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
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct SPD { void* px; UnkSharedCount pn; };
struct SPB : UnkSharedPtr { SPB(const SPD& r) : UnkSharedPtr(r.px, r.pn) {} };
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_00517E30(void*, const void*);
class CVector_GAIA_2ND {
public:
    f32 x, y, z;
    CVector_GAIA_2ND() { func_001F94C0(this); }
    CVector_GAIA_2ND(const void* p) { func_00517E30(this, p); }
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {}
};
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_0099F1C0[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct CC_00994640;
extern "C" void func_00994610(CC_00994640*);
extern "C" void func_00992310(CC_00994640*, u32, s32);
struct CC_00994640 {
    u64 w[2];
    CC_00994640();
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_0099F1C0);
            func_0067B560();
        }
        func_00992310(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00994640 make1(long k) {
    u32 a[1];
    a[0] = k;
    CC_00994640 t;
    func_00994610(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
static inline CC_00994640 make2(long k, long l) {
    u32 a[2];
    a[0] = k;
    a[1] = l;
    CC_00994640 t;
    func_00994610(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct W1 {
    CC_00994640 b;
    W1(Idx k) { b = make1(k.v); }
};
struct W2 {
    CC_00994640 b;
    W2(Idx k, Idx l) { b = make2(k.v, l.v); }
};
struct CO_00994210_00994490 {
    u32 w[3];
    CO_00994210_00994490() { u32* p = w; for (u32 i = 0; i < 3; i++) p[i] = 0; }
    void assign(const char* s);
    ~CO_00994210_00994490();
};
extern "C" void func_00994210(CO_00994210_00994490*, const char*);
inline void CO_00994210_00994490::assign(const char* s) { func_00994210(this, s); }
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
struct CMessage_GAIA_2ND {
    u32 unk0; u32 unk4; u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND { CVector_GAIA_2ND* p; C_0086EF58(CVector_GAIA_2ND* v) : p(v) {} virtual ~C_0086EF58() {} };
struct Message_MsgSSoIsBallReflect : CMessage_GAIA_2ND { u8 b; Message_MsgSSoIsBallReflect() {} virtual ~Message_MsgSSoIsBallReflect() {} };
struct Message_MsgSSoIsDisableBallHit : CMessage_GAIA_2ND { u8 b; Message_MsgSSoIsDisableBallHit() {} virtual ~Message_MsgSSoIsDisableBallHit() {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0099A570 {
public:
    char p0[4]; u16 u4; char p6[0x1C - 6];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND*);
    V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15) V8(16) V8(17) V8(18) V8(19)
    virtual void v160(CMessage_GAIA_2ND*); virtual void v161(CMessage_GAIA_2ND*);
};
struct M { u8 b[0x40]; };
struct CC_001FE730 { u32 w[4]; CC_001FE730(s32); };
struct CC_001FE960 { u32 w[4]; CC_001FE960(s32); };
struct E70_0099A570 { u8 p[0x520]; CVector_GAIA_2ND v520; u8 p530[0x1354 - 0x530]; f32 f1354; };
class O : public UnkVirt_0099A570 {
public:
    u8 u20[4]; u8 p1[0x4D0 - 0x24]; M m4D0; u8 p2[0x520 - 0x510]; CVector_GAIA_2ND v520;
    u8 p3[0x5A0 - 0x530]; CVector_GAIA_2ND v5A0;
    u8 p4[0xE70 - 0x5B0]; E70_0099A570* pE70; s32 uE74;
    u8 p5[0xEE0 - 0xE78]; f32 fEE0; u8 bEE4; u8 p6[0xEF0 - 0xEE5]; s32 uEF0;
    u8 p7[0xEF9 - 0xEF4]; u8 bEF9;
};
struct Msg { s32 u0; u8 p[0x18]; u8 u1C[4]; };
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0300[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            __register_global_object(D_009A02A0, (void*)func_002AF400, D_009A0300);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct PX_0099A570 { char p[0x14C]; char u14C[4]; };
struct PP_0099A570 { PX_0099A570* p; };
extern "C" PP_0099A570** D_00872D68;
static inline PX_0099A570* camObj() {
    PP_0099A570* p = *D_00872D68;
    return p ? p->p : 0;
}
extern "C" char D_0099F9F0[];
extern "C" char D_0099FA28[];
extern "C" char D_0099FA40[];
extern Idx D_008731D0;
extern Idx D_008731D4;
extern Idx D_008731DC;
extern Idx D_008731E8;
extern void* D_008731B8;
extern "C" s32 D_00872B90;
extern "C" s32 D_00872B94;
extern "C" void* D_00872F48;
extern "C" s32 func_009941A0(void*, s32);
extern "C" CVector_GAIA_2ND func_001F9D00(const M&);
extern "C" void* func_002A5FC0(const CC_00994640&);
extern "C" u32 func_002A64D0(void*);
extern "C" u32 func_002A61B0(void*, const CC_00994640&);
extern "C" SPD func_009928C0(const u32&, const s32&, const CVector_GAIA_2ND&, const CVector_GAIA_2ND&, const CO_00992360_00994490&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPB);
extern "C" void func_001FA490(M*, const M*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" s32 func_002AF780(void*, s32, M*, s32, s32);
extern "C" UnkVirt_0099A570* func_001ED790(void*, s32, s32);
extern "C" void* func_0016B850(void*);
extern "C" CVector_GAIA_2ND func_009866C0(const CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" CVector_GAIA_2ND func_009853F0(const CVector_GAIA_2ND&, const CVector_GAIA_2ND&);
extern "C" void Vec3_Normalize(CVector_GAIA_2ND*);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_0023AF60(O*, s32);
extern "C" void* func_001FEE70(const CC_001FE730&, const CC_001FE960&);
extern "C" s32 func_0023AD70(O*, const CO_00992360_00994490&, s32, void*, M*);
extern "C" void func_0023B0A0(O*, s32);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
static inline const CVector_GAIA_2ND& Ref(const CVector_GAIA_2ND& v) { return v; }
extern "C" s32 func_0099A570(O* s, Msg* m) {
    if (s->u4 & 1) return 0;
    if (!func_009941A0(m->u1C, (s32)D_0099F9F0) || !func_009941A0(m->u1C, (s32)D_0099FA28)) return 0;
    if (s->bEE4) {
        CVector_GAIA_2ND a(Ref(func_001F9D00(s->m4D0)));
        CVector_GAIA_2ND z(0.0f, 0.0f, 0.0f);
        u32 mask = 0;
        s32 one = 1;
        CO_00992360_00994490 str(D_0099FA28);
        InvokeTargetByIdWithFileLine(s->u20, D_0099FA40, 0x196, m->u0, func_009928C0(mask, one, a, z, str));
        M q;
        func_001FA490(&q, &s->m4D0);
        func_001FA090(&q, 50.0f, 50.0f, 50.0f);
        func_002AF780(FxMgr(), 0xED, &q, 0, 1);
        s->v4g();
    } else {
    void* g = func_0016B850(func_001ED790(D_00872F48, 0, 0));
    if (!func_009941A0(g, D_00872B94)) return 0;
    UnkVirt_0099A570* p = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoIsBallReflect m1;
    p->v160(&m1);
    Message_MsgSSoIsDisableBallHit m2;
    p->v161(&m2);
    if (!func_009941A0(g, D_00872B90) && (m2.b || s->bEF9)) {
    if (m1.b || s->bEF9) {
        CVector_GAIA_2ND pos;
        C_0086EF58 q(&pos);
        p->v63(&q);
        func_009853F0(s->v5A0, func_009866C0(&s->pE70->v520, &s->v520));
        s->v5A0.y = -20.0f;
        Vec3_Normalize(&s->v5A0);
        func_001F94D0(&s->v5A0, s->pE70->f1354);
        func_0023AF60(s, s->uEF0);
        void* sh = func_001FEE70(CC_001FE730(0x13), CC_001FE960(0x13));
        s->uEF0 = func_0023AD70(s, CO_00992360_00994490(D_0099FA28), s->uE74, sh, &s->m4D0);
        func_0023B0A0(s, 1);
        s->bEE4 = 1;
        s->fEE0 = 60.0f;
        CVector_GAIA_2ND w(pos);
        CVector_GAIA_2ND cam(camObj()->u14C);
        func_001F92F0(&w, &cam);
        func_001F94D0(&w, 1.0f);
        func_001F92E0(&w, &cam);
        func_002C5C30(0x1426A9, 0, 0, 0);
    }
    return 0;
    }
    {
        CVector_GAIA_2ND a(Ref(func_001F9D00(s->m4D0)));
        CVector_GAIA_2ND z(0.0f, 0.0f, 0.0f);
        u32 mask = func_002A64D0(func_002A5FC0(W1(D_008731D0).b));
        mask = func_002A61B0(D_008731B8, W2(D_008731D0, D_008731D4).b);
        mask = func_002A61B0((void*)mask, W2(D_008731DC, D_008731E8).b);
        s32 one = 1;
        CO_00992360_00994490 str(D_0099F9F0);
        InvokeTargetByIdWithFileLine(s->u20, D_0099FA40, 0x1E8, m->u0, func_009928C0(mask, one, a, z, str));
    }
    }
    return 1;
}
