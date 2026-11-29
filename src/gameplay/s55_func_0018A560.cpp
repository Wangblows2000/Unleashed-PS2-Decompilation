#include "common.h"
class UnkVirt_0018A560 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32 a); };
extern "C" void* func_0016E820(void* a);
extern "C" s32 func_00100740(void* a, s32 b);
extern "C" s32 func_0018D630(void* a);
extern "C" void func_000DCC90(void* a, s32 b);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* a, s32 b);
extern s32 D_00870BB4;
struct V16 { char b[16]; } __attribute__((aligned(16)));
extern "C" void func_0018A560(UnkVirt_0018A560* p) {
    s32 g = *(volatile s32*)&D_00870BB4;
    if (func_00100740(func_0016E820(p), g)) {
        if (func_0018D630(p)) p->v32();
        V16 tmp;
        func_000DCC90(&tmp, D_00870BB4);
        func_0016E760(p, &tmp);
        func_000D2760(&tmp, -1);
        p->v24();
    }
    p->v36(0x30);
}
