#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001FA490(void* d, const void* s);
struct M {
    f32 m[16];
    M() {}
    M(const M& o) { func_001FA490(this, &o); }
};
class UnkVirt_00170090 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(V* a, V* b); };
extern "C" UnkVirt_00170090* func_00170A40();
extern "C" V func_001835D0(UnkVirt_00170090* o);
extern "C" f32 func_001F9300(const V* a, const V* b);
extern "C" V func_001F9310(const V* a, const V* b);
extern "C" void Vec3_Normalize(V* a);
extern "C" void func_001F9B80(M* m, const V* a, const V* b, const V* c);
extern "C" void func_001FA0E0(M* m);
extern "C" void func_00183ED0(UnkVirt_00170090* o, M* a, M* b);
extern "C" void func_00170090() {
    UnkVirt_00170090* o = func_00170A40();
    V a;
    V b;
    o->v46(&a, &b);
    V c = func_001835D0(o);
    M m;
    M m2;
    if (fabsf(func_001F9300(&b, &c)) > 0.9f) {
        V n = func_001F9310(&a, &c);
        Vec3_Normalize(&n);
        V u = func_001F9310(&c, &n);
        func_001F9B80(&m, &u, &c, &n);
    } else {
        V n = func_001F9310(&b, &c);
        Vec3_Normalize(&n);
        V u = func_001F9310(&n, &c);
        func_001F9B80(&m, &n, &c, &u);
    }
    func_001FA490(&m2, &m);
    func_001FA0E0(&m2);
    func_00183ED0(o, &m, &m2);
}
