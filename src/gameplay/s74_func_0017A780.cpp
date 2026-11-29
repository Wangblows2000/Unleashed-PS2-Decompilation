#include "common.h"
class Vc { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(u64*); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(u64*); };
extern "C" Vc* func_0016C030(void*);
extern "C" void func_00185E20(void*, u64*);
extern "C" void func_001903A0(void*, f32);
extern "C" int func_00182E50(void*);
extern "C" void func_0016ABF0(void*, u64);
extern "C" void func_0018E990(void*, u64);
extern "C" void func_0018F300(void*);
extern "C" int func_00178630(void*, int);
extern "C" void func_0018A480(void*, int);
extern "C" void func_0017A780(void* self, u64 x) {
    Vc* s2 = func_0016C030(self);
    func_00185E20(s2, &x);
    func_001903A0(s2, *(f32*)&x);
    u8 s1 = func_00182E50(s2);
    func_0016ABF0(self, x);
    u8 s0 = func_00182E50(s2);
    func_0018E990(s2, x);
    func_0018F300(s2);
    if (s0 && !s1) s2->v22();
    else if (!s0 && s1) s2->v23();
    if (func_00178630((char*)func_0016C030(self) + 0x120, 3)) func_0018A480(s2, 0);
    s2->v38(&x);
    s2->v42(&x);
}
