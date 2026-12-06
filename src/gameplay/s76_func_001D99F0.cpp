#include "common.h"
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" void* func_001ED970(void*);
extern "C" void CsdDisp_HandleEvent(void*, void*, void*);
extern "C" void* D_00872F48;
extern "C" f32 D_00872F28;
extern "C" char D_007BDD38[];
extern "C" char D_007BDD40[];
class B { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(int); char p0[272]; int h; char p1[3300]; f32 w; char p2[8]; u32 n; };
template<class T> inline const T& mn(const T& a, const T& b) { return (b < a) ? b : a; }
template<class T> inline const T& mx(const T& a, const T& b) { return (a < b) ? b : a; }
static inline f32 G(B* s) {
    int a; f32 b;
    if (func_00167510(s->h, &a, &b, 0x134)) return b * func_00167660(a);
    return D_00872F28;
}
extern "C" void func_001D99F0(B* s) {
    s->n = s->n + 1;
    CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDD38, D_007BDD40);
    f32 f20 = (f32)s->n * G(s);
    f32 lim = (f32)s->n * G(s);
    f32 v = s->w + f20;
    f32 t = (lim < v) ? lim : v; s->w = (0.0f > t) ? 0.0f : t;
    s->v36(0x2E);
}
