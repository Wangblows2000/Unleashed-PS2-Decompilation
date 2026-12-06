#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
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
struct SP {
    void* px;
    SC pn;
};
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_00975590[];
extern "C" u8 D_00977400[];
extern "C" Idx D_00873210;
extern "C" Idx D_0087321C;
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
static inline CC_008EAFF0 make(Idx k0, Idx k1, s32 k2) {
    s32 a[3];
    a[0] = k0.v;
    a[1] = k1.v;
    a[2] = k2;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 3; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_008EAFF0& b);
inline u32 getmask(Idx k0, Idx k1, s32 k2) {
    CC_008EAFF0 m;
    m = make(k0, k1, k2);
    return func_002A5FC0(m);
}
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_00900850 {
public:
    char pad0[4];
    u16 h4;
    char pad[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_00900850 {
    u8 p20[0x520 - 0x20];
    u8 m520[0x600 - 0x520];
    u8 m600[0x68C - 0x600];
    u8 m68C[0x704 - 0x68C];
    s32 f704;
    f32 f708;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983650[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, Mtx* m, s32 b, s32 c);
void func_002F37D0(void* p);
CVector_ENM_NIGH func_001F93C0(const void* p);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
SP Message_MsgDamage_ENM_NIGH_MakeSharedPtr_2_ENM_NIGH(const u32& m, const void* p, const CVector_ENM_NIGH& v);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983650);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" s32 func_00900850(S* s, s32* prm) {
    if (s->h4 & 1) return 0;
    func_002F37D0(s->m68C);
    CVector_ENM_NIGH v = func_001F93C0(s->m600);
    func_001F94D0(&v, s->f708);
    CVector_ENM_NIGH pos(v);
    u32 mask = getmask(D_00873210, D_0087321C, 0x10);
    {
        SP r = Message_MsgDamage_ENM_NIGH_MakeSharedPtr_2_ENM_NIGH(mask, s->m520, pos);
        InvokeTargetByIdWithFileLine((u8*)s + 0x20, D_00977400, 0x12D, *prm, r);
    }
    Mtx m(s->v24());
    if (s->f704 == 0) func_002AF780(GetMgr(), 0, &m, 0, 1);
    s->h4 |= 1;
    return 1;
}
