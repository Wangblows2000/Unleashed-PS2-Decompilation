#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() {}
    C_0084A2C0(void* src);
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_000DB420(void* d, const void* s);
extern "C" void func_00517E30(C_0084A2C0* d, void* s);
inline C_0084A2C0::C_0084A2C0(void* src) { func_00517E30(this, src); }
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_002B0A50(const C_0084A2C0& a);
struct Q { f32 a, b, c, d; };
struct Info {
    u8 a, b;
    f32 c;
    char pad[8];
    C_0084A2C0 v;
    Q q;
    Info& operator=(const Info& o) { a = o.a; b = o.b; c = o.c; func_000DB420(&v, &o.v); q = o.q; return *this; }
};
struct R { int x; int type; char pad[8]; Info info; char tail[0x10]; };
extern "C" Info CVector_Construct36(void);
extern "C" R func_00266320(void* s);
class C_0084A630 { public: int a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_00852918 : public C_0084A630 { public: C_0084A2C0* p; C_00852918(C_0084A2C0* q) : p(q) {} virtual ~C_00852918() {} };
class C_00850998 : public C_0084A630 { public: C_0084A2C0* p; C_00850998(C_0084A2C0* q) : p(q) {} virtual ~C_00850998() {} };
class UnkVirt_002B10B0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void get0(C_0084A630* a); virtual void get1(C_0084A630* a); };
struct CB { long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct SC { CB* pi; SC(const SC& o) : pi(o.pi) { if (pi) pi->use++; } ~SC() { if (pi) pi->release(); } };
struct SP { void* px; SC pn; };
struct Tg { Tg() {} Tg(const Tg&) {} };
extern "C" SP func_002B25A0(Tg t, void* a, void* b, void* c);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, int c, int d, SP p);
extern "C" void* func_00164070(void);
extern "C" void func_002B21E0(void*);
extern "C" UnkVirt_002B10B0* func_001ED790(void*, int, int);
extern "C" void* D_00872F48;
extern "C" char D_007CDB40[];
struct T {
    char pad0[0x60];
    Info info;      // 0x60
    C_0084A2C0 v90; // 0x90
    C_0084A2C0 vA0; // 0xA0
    f32 b0;         // 0xB0
    char padB4[0xC];
    char c0[0x10];
    char d0[0x10];
    char e0[0x10];
    s32 f0, f4, f8; s32 fc;
    C_0084A2C0 v100;
    C_0084A2C0 v110;
};
extern "C" void CPlayer2DNormalCameraNew_vfunc04(T* t) {
    UnkVirt_002B10B0* o;
    int k;
    char* s = (char*)func_00164070();
    t->info = CVector_Construct36();
    func_002B21E0(t);
    o = func_001ED790(D_00872F48, 0, 0);
    k = *(int*)(s + 0x344);
    C_0084A2C0 va;
    func_001F94C0(&va);
    C_00852918 a(&va);
    if (o) o->get0(&a);
    func_000DB420(&va, a.p);
    C_0084A2C0 vb;
    func_001F94C0(&vb);
    C_00850998 b(&vb);
    if (o) o->get1(&b);
    func_000DB420(&vb, b.p);
    if (t->info.a) {
        SP p = func_002B25A0(Tg(), t->c0, t->d0, t->e0);
        InvokeTargetByIdWithFileLine(s + 0x20, D_007CDB40, 0xE9, k, p);
    }
    func_001F94C0(&t->vA0);
    t->b0 = *(f32*)(s + 0x168);
    t->f0 = 0;
    t->f4 = 0x3F800000;
    t->f8 = 0;
    func_000DB420(&t->v110, &va);
    func_000DB420(&t->v100, &vb);
    C_0084A2C0 d = func_000ED2F0(C_0084A2C0(s + 0x14C), C_0084A2C0(s + 0x164));
    func_000DB420(&t->v90, &func_002B0A50(d));
    R r = func_00266320(s);
    if (r.type == 6) {
        t->info = r.info;
    } else {
        t->info = CVector_Construct36();
    }
}
/* CPlayer2DNormalCameraNew_vfunc04 was func_002B10B0 (address 0x002B10B0); evidence: analysis/naming/names.csv */
