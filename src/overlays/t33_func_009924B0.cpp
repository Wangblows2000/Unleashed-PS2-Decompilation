#include "common.h"
struct C_0086DC28;
extern "C" void func_001F9760(C_0086DC28*, const C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28(const C_0086DC28& o) { func_001F9760(this, &o); }
    virtual ~C_0086DC28() {}
};
struct V4 { f32 x, y, z, w; };
struct M { u8 b[0x40]; };
class C_0086DB50 {
public:
    s32 m0; s32 m4; s32 m8;
    C_0086DB50() : m0(0) {}
    virtual ~C_0086DB50() {}
};
class C_0086DAE0 : public C_0086DB50 {
public:
    C_0086DC28 v;
    C_0086DAE0(const C_0086DC28& p) : v(p) {}
    virtual ~C_0086DAE0() {}
};
class C_0086DAD0 : public C_0086DB50 {
public:
    V4 q;
    C_0086DAD0(const V4& p) { q = p; }
    virtual ~C_0086DAD0() {}
};
class C_0086DAC0 : public C_0086DB50 {
public:
    C_0086DAC0() {}
    virtual ~C_0086DAC0() {}
};
class UnkVirt_009924B0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(C_0086DB50*); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(C_0086DB50*); virtual void v65(); virtual void v66(); virtual void v67(C_0086DB50*);
};
class C_0086DC10 {
public:
    long use; long weak;
    virtual ~C_0086DC10();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct Count {
    C_0086DC10* pi;
    Count(const Count& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~Count() { if (pi != 0) pi->release(); }
};
struct SP {
    void* px;
    Count pn;
};
struct G { u8 p[0x6F8]; void* u6F8; };
struct S { u8 p0[0x20]; u8 u20[0xB0]; C_0086DC28 uD0; f32 uE0; u8 p1[0xF0 - 0xE4]; u8 uF0[4]; };
extern G* D_00872CE8;
extern void* D_00872F48;
extern "C" M D_007C2DE0;
extern "C" char D_0099D460[];
extern "C" UnkVirt_009924B0* func_001ED790(void*, s32, s32);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" void func_001FA490(M*, const M*);
extern "C" void func_001F9F50(M*, s32);
extern "C" V4 func_001F8B90(const M&);
extern "C" SP func_00994060(void*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SP);
extern "C" void func_00299D90(void*, s32);
extern "C" void func_009924B0(S* s) {
    UnkVirt_009924B0* o = func_001ED790(D_00872F48, 0, 0);
    if (o != 0) {
        C_0086DAE0 a(s->uD0);
        o->v64(&a);
        M m;
        func_001FA490(&m, &D_007C2DE0);
        func_001F9F50(&m, (s32)(182.04444885253906f * s->uE0));
        const V4& q = func_001F8B90(m);
        C_0086DAD0 b(q);
        o->v67(&b);
        C_0086DAC0 c;
        func_001ED790(D_00872F48, 0, 0)->v45(&c);
        SP r = func_00994060(s->uF0);
        InvokeTargetByIdWithFileLine(s->u20, D_0099D460, 0x145E, func_001ED750(D_00872F48, 0, 0), r);
    }
    void* p = D_00872CE8->u6F8;
    func_00299D90(p, 1);
    func_00299D90(p, 0);
}
