#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class UnkVirt_00190040 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual CVector v47(CVector a);
};
extern "C" CVector func_0016E060(UnkVirt_00190040* s);
extern "C" CVector func_000DB420(void* out, const CVector& src);
extern "C" f32 func_001F93A0(const CVector* v);
extern "C" CVector func_001F93C0(const CVector* v);
extern "C" f32 func_001F9300(const CVector* a, const CVector& b);
extern "C" CVector func_001F9310(const CVector* a, const CVector* b);
extern "C" s32 func_00190040(UnkVirt_00190040* s, f32* out, u8* flag, f32 lim) {
    CVector e(0.0f, 0.0f, 1.0f);
    CVector d(0.0f, 1.0f, 0.0f);
    CVector r = func_0016E060(s);
    CVector v(r.x, 0.0f, r.y);
    func_000DB420(&e, s->v47(e));
    if (func_001F93A0(&v) > lim) {
        *out = func_001F9300(&e, func_001F93C0(&v));
        CVector c = func_001F9310(&e, &d);
        f32 k = func_001F9300(&c, func_001F93C0(&v));
        if (k < 0.0f) *flag = 1;
        else *flag = 0;
        return 1;
    }
    return 0;
}
