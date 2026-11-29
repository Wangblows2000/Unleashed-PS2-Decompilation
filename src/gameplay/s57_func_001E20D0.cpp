#include "common.h"
class UnkVirt_001E20D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); };
struct V16 { char b[16]; } __attribute__((aligned(16)));
extern "C" int D_00871070;
extern "C" int D_0087106C;
extern "C" int D_008710FC;
extern "C" int D_00871100;
extern "C" int D_00871068;
extern "C" int func_0018FD90(void*);
extern "C" void func_0018BAB0(void*, int);
extern "C" int func_0018D630(void*);
extern "C" int func_001E47D0(void*);
extern "C" void func_001E4880(void*, int);
extern "C" int func_001E6A50(void*);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_001E20D0(UnkVirt_001E20D0* s) {
    if (func_0018FD90(s)) func_0018BAB0(s, 0);
    if (func_0018D630(s)) s->v32();
    if (func_001E47D0(s)) { func_001E4880(s, 0); }
    else if (func_001E6A50(s)) {
        V16 t;
        func_000DCC90(&t, D_008710FC);
        func_0016E760(s, &t);
        func_000D2760(&t, -1);
    } else {
        V16 t;
        func_000DCC90(&t, D_0087106C);
        func_0016E760(s, &t);
        func_000D2760(&t, -1);
    }
}
