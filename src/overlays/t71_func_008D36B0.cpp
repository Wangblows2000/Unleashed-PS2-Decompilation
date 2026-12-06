#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH* p);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
extern "C" CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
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
struct M40 { char b[0x40]; };
class UnkVirt_008D36B0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" {
extern char D_00972C08[];
extern char D_00972C28[];
extern char D_00972C48[];
extern char D_00972C60[];
extern u8 D_00972CE0[];
s32 func_008D7460(void* a, const char* b);
void func_002F7D40(void* obj, M40* out, void* self);
CVector_ENM_NIGH func_001F9D00(const M40* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
void func_001FA490(M40* d, const void* s);
CVector_ENM_NIGH func_001FA620(const M40* m, const CVector_ENM_NIGH& v);
SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(const s32& a, const CVector_ENM_NIGH& b, const CVector_ENM_NIGH& c);
SPD func_008D6A30(const s32& a);
u8 InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
s32 func_0010BB70(void* a);
}
static inline bool Eq(s32 a, s32 b) { return b == a; }
extern "C" s32 func_008D36B0(UnkVirt_008D36B0* o, u8* p) {
    u8* self = (u8*)o;
    s32 kind = 0;
    s32 idx = 3;
    if (!func_008D7460(p + 0x10, D_00972C08)) {
        kind = 1;
        idx = 1;
    } else if (!func_008D7460(p + 0x10, D_00972C28)) {
        kind = 1;
        idx = 0;
    } else if (!func_008D7460(p + 0x10, D_00972C48)) {
        kind = 1;
        idx = 2;
    } else if (!func_008D7460(p + 0x10, D_00972C60)) {
        kind = 2;
    }
    if (kind == 1) {
        M40 m;
        func_002F7D40(self + 0xDE0 + idx * 0x90, &m, self);
        s32 one = 1;
        CVector_ENM_NIGH t = func_001F9D00(&m);
        CVector_ENM_NIGH u;
        if (*(u8**)(self + 0xD84)) {
            u8* q = *(u8**)(self + 0xD84);
            func_008D0250(&u, func_008D29B0(*(CVector_ENM_NIGH*)(q + 0x20), *(f32*)(q + 0x30)));
            M40 m2;
            func_001FA490(&m2, o->v24());
            func_008D0250(&u, func_001FA620(&m2, u));
        } else {
            func_008D0250(&u, *(CVector_ENM_NIGH*)(self + 0xCE0));
        }
        InvokeTargetByIdWithFileLine(self + 0x20, D_00972CE0, 0x925, *(s32*)p, Message_MsgDamage_ENM_NIGH_MakeSharedPtr_ENM_NIGH(one, t, u));
    } else if (kind == 2) {
        if (Eq(func_0010BB70(self + 0x20), *(s32*)p)) return 1;
        s32 k;
        if (*(f32*)(self + 0xA64) == 10.0f) k = 1;
        else k = 2;
        u8 ok = InvokeTargetByIdWithFileLine(self + 0x20, D_00972CE0, 0x934, *(s32*)p, func_008D6A30(k));
        if (ok && *(s32*)(self + 0xA60) == 0) *(s32*)(self + 0xA60) = 1;
    }
    return 1;
}
