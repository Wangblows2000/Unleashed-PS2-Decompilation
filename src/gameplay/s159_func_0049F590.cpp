#include "common.h"
class UV { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); };
class UX : public UV { public: char pad[0x14D8 - 4]; int h; };
extern u32 D_00873894;
extern "C" int func_00167510(int, void*, void*, int);
extern "C" u32 func_001E98B0(int);
extern "C" u32 func_001DB1A0(void*);
extern "C" void func_001DA840(void*, u32);
extern "C" void func_001D9240(void*, u32);
extern "C" void func_0049F590(UX* self, u32 a) {
    int i1; f32 f1;
    u32 x;
    if (func_00167510(self->h, &i1, &f1, 0x143)) x = (u32)(f1 * (f32)func_001E98B0(i1));
    else x = D_00873894;
    if (x < a + func_001DB1A0(self)) {
        int i2; f32 f2;
        u32 y;
        if (func_00167510(self->h, &i2, &f2, 0x143)) y = (u32)(f2 * (f32)func_001E98B0(i2));
        else y = D_00873894;
        a = y - func_001DB1A0(self);
    }
    func_001DA840(self, a);
    func_001D9240(self, a);
    self->v48();
}
