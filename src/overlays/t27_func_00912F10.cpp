#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" void func_001FA490(void* m, const void* p);
struct MD { char b[0x40]; MD(const void* p) { func_001FA490(this, p); } };
class UnkVirt_00912F10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
struct H;
extern "C" void func_00201E80(H* h, s32 a);
extern "C" s32 func_00201E90(H* h, V* a, V* b, V* c, V* d, s32 e);
struct H {
    s32 v;
    void init(s32 a) { func_00201E80(this, a); }
    s32 test(V* a, V* b, V* c, V* d, s32 e) { return func_00201E90(this, a, b, c, d, e); }
};
extern "C" s32 D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" V func_001F9D00(const MD* m);
extern "C" V func_001F9C80(const MD* m);
extern "C" V func_001F9C90(const MD* m);
extern "C" V func_001F9CA0(const MD* m);
extern "C" V func_001F93C0(const V& v);
extern "C" void func_001F94D0(V* v, f32 s);
extern "C" s32 func_001ECFA0(s32 a);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" f32 func_001F93A0(const V* v);
extern "C" double func_00688688(f32 f);
extern "C" s32 func_00539590(double a, double b);
extern "C" void func_00912F10(UnkVirt_00912F10* s) {
    char* o = (char*)s;
    H h;
    V a;
    V b;
    MD m(s->v24());
    V p = func_001F9D00(&m);
    V x = func_001F9C80(&m);
    V y = func_001F9C90(&m);
    V z = func_001F9CA0(&m);
    func_001F93C0(x);
    func_001F94D0(&x, 20.0f);
    func_001F93C0(y);
    func_001F94D0(&y, 20.0f);
    func_001F93C0(z);
    func_001F94D0(&z, 20.0f);
    p.y = x.y;
    h.init(func_001ECFA0(D_00872F48));
    if (h.test(&b, &a, &p, &x, D_00872FAC)) {
        V d = func_008D2A00(b, p);
        if (func_00539590(func_00688688(func_001F93A0(&d)), 6.0)) {
            *(s32*)(o + 0x118C) = 0;
        } else {
            *(s32*)(o + 0x118C) = 1;
        }
    } else {
        *(s32*)(o + 0x118C) = 1;
    }
}
