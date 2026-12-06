#include "common.h"
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_0092AEB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_0092AEB0 {
    char pad0[0xA94 - 0x20];
    char mA94[0x1060 - 0xA94];
    s32 f1060;
};
struct Rec { s32 a, b, c, d; u8 e; };
struct Q { char pad[0x10]; Rec* r; };
struct G { char pad[0x2C]; f32 f2C; f32 f30; };
extern "C" G* func_002EF640();
extern "C" CVector_ENM_NIGH func_001FA620(const Mtx& m, const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(void* p, const CVector_ENM_NIGH& c);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 s);
extern "C" void func_002F3760(Rec* r, CVector_ENM_NIGH* v);
extern "C" s32 func_002F37E0(void* p);
extern "C" s32 func_0092AEB0(S* self, Q* q) {
    q->r->b = 0;
    if (self->f1060 == 3) {
        q->r->a = 2;
        q->r->c = (s32)func_002EF640()->f2C;
        CVector_ENM_NIGH v;
        Mtx m(self->v24());
        func_008D0250(&v, func_001FA620(m, CVector_ENM_NIGH(0.0f, 0.0f, 1.0f)));
        func_001F94D0(&v, 10.0f);
        func_002F3760(q->r, &v);
    } else {
        q->r->c = (s32)func_002EF640()->f30;
    }
    q->r->d = func_002F37E0(self->mA94);
    q->r->e = 0;
    return 1;
}
