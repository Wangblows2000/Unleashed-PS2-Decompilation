#include "common.h"
class UnkVirt_001E31E0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); };
struct V16 { char b[16]; } __attribute__((aligned(16)));
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" int D_00871064; extern "C" int D_00871108; extern "C" int D_00871128;
extern "C" int func_001856C0(void*, int);
extern "C" void func_001856D0(void*, int);
extern "C" C_0084A2C0 func_0016E680(void*);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_0016E560(void*, void*);
extern "C" void func_0016E5F0(void*, void*);
extern "C" void func_001E3440(void*);
extern "C" void func_00187B60(void*);
extern "C" void func_001E31E0(UnkVirt_001E31E0* s) {
    V16 t1, t2, t3;
    if (!func_001856C0(s, 0x34)) {
        func_001856D0(s, 0x34);
        C_0084A2C0 a = func_0016E680(s);
        C_0084A2C0 b = func_00183250(s);
        { func_000DCC90(&t1, D_00871064); func_0016E760(s, &t1); func_000D2760(&t1, -1); }
        func_001E3440(s);
        s->v48();
        { func_000DCC90(&t2, D_00871108); func_0016E560(s, &t2); func_000D2760(&t2, -1); }
        { func_000DCC90(&t3, D_00871128); func_0016E5F0(s, &t3); func_000D2760(&t3, -1); }
        func_00187B60(s);
    }
}
