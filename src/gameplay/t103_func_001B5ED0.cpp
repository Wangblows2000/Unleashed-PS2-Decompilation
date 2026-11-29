#include "common.h"
class UnkVirtB_001B5ED0 { public: char pad[0x1C]; virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5(); virtual void w6(); virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16();  virtual void w17(); };
class UnkVirt_001B5ED0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();  virtual void v41(s32 a); char p4[0x3FC - 4]; char o3FC[4]; };
struct S { char pad[0x75]; u8 b75; char p76[2]; f32 f78; };
extern "C" UnkVirt_001B5ED0* func_00164070();
extern "C" f32 func_001D7500(UnkVirt_001B5ED0* p);
extern "C" f32 func_001D7510(UnkVirt_001B5ED0* p);
extern "C" f32 func_00184230(UnkVirt_001B5ED0* p);
extern "C" void func_001B60A0(S* s, u8 b);
extern "C" f32 func_0016E3B0(UnkVirt_001B5ED0* p);
extern "C" UnkVirtB_001B5ED0* func_002D6400(void* p, s32 k);
inline void Fire(S* s, UnkVirt_001B5ED0* p) {
    if (s->b75) {
        func_002D6400(p->o3FC, 0xB)->w17();
        p->v41(0);
    } else {
        p->v41(1);
    }
}
extern "C" void func_001B5ED0(S* s) {
    UnkVirt_001B5ED0* p = func_00164070();
    f32 lo = func_001D7500(p);
    f32 hi = func_001D7510(p);
    f32 v = func_00184230(p);
    if (lo <= v && v < hi) s->b75 = 1;
    else s->b75 = 0;
    func_001B60A0(s, s->b75);
    if (v < lo) return;
    f32 old = s->f78;
    s->f78 = func_0016E3B0(p);
    if (old <= 10.0f && 10.0f < s->f78) {
        Fire(s, p);
    } else if (old <= 50.0f && 50.0f < s->f78) {
        Fire(s, p);
    }
}
