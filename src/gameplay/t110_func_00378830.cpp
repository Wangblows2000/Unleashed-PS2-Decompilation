#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Hit {
    bool hit;
    char pad[0xF];
    V nrm;
    V pos;
    char tail[0x10];
    Hit() : hit(false), nrm(0.0f, 1.0f, 0.0f), pos(0.0f, 0.0f, 0.0f) {}
};
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(const V&, V);
};
class S : public B {
public:
    char pad2[0x520 - 0x20];
    char f520[0x59C - 0x520];
    void* p59C;
    char f5A0[4];
};
extern "C" void func_00212DD0(void*, void*);
extern "C" void func_002119A0(void*, void*);
extern "C" void func_0020F470(void*, f32);
extern "C" V func_00212E20(void*);
extern "C" V func_0016FF70(void*);
extern "C" V func_001F93C0(const V&);
extern "C" V func_000DB420(const V&, const V&);
extern "C" void func_00211A00(void*, Hit*, const V&, s32, f32);
extern "C" f32 func_001F9300(const V&, const V&);
extern "C" f32 func_0067B488(f32);
extern "C" V func_00212E90(void*);
extern "C" void func_00278B40(S*, V*);
extern "C" void func_00378830(S* s) {
    if (!s->p59C) return;
    func_00212DD0(s->p59C, s->f520);
    func_002119A0(s->p59C, s->f5A0);
    func_0020F470(s->p59C, 0.016666668f);
    V e = func_00212E20(s->p59C);
    Hit h;
    V p = func_0016FF70(s->f5A0);
    func_000DB420(p, func_001F93C0(p));
    func_00211A00(s->p59C, &h, func_0016FF70(&p), 1, 0.016666668f);
    if (h.hit) {
        f32 deg = (f32)(s32)(10430.381f * func_0067B488(func_001F9300(h.nrm, V(0.0f, 1.0f, 0.0f))));
        if (deg >= 8192.0f) s->v38();
        else s->v39(func_00212E90(s->p59C), h.nrm);
        return;
    }
    func_00278B40(s, &e);
}
