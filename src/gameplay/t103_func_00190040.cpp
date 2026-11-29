#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_00190040 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual C_0084A2C0 v47(C_0084A2C0 a);
};
extern "C" C_0084A2C0 func_0016E060(UnkVirt_00190040* s);
extern "C" C_0084A2C0 func_000DB420(void* out, const C_0084A2C0& src);
extern "C" f32 func_001F93A0(const C_0084A2C0* v);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0* v);
extern "C" f32 func_001F9300(const C_0084A2C0* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_001F9310(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" s32 func_00190040(UnkVirt_00190040* s, f32* out, u8* flag, f32 lim) {
    C_0084A2C0 e(0.0f, 0.0f, 1.0f);
    C_0084A2C0 d(0.0f, 1.0f, 0.0f);
    C_0084A2C0 r = func_0016E060(s);
    C_0084A2C0 v(r.x, 0.0f, r.y);
    func_000DB420(&e, s->v47(e));
    if (func_001F93A0(&v) > lim) {
        *out = func_001F9300(&e, func_001F93C0(&v));
        C_0084A2C0 c = func_001F9310(&e, &d);
        f32 k = func_001F9300(&c, func_001F93C0(&v));
        if (k < 0.0f) *flag = 1;
        else *flag = 0;
        return 1;
    }
    return 0;
}
