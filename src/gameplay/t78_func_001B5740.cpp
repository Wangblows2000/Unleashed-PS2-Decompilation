#include "common.h"
class UnkVirt_001B5740 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual int v20(void* a);
    char pad[0x110]; void* p114;
};
extern "C" UnkVirt_001B5740* func_00164070();
extern "C" int func_00167510(void* p, int* k, f32* f, int id);
extern "C" f32 func_00167660(int k);
extern "C" f32 func_00164080(void* self);
extern "C" void func_001856E0(void* p, int a);
extern "C" double func_00688688(f32 x);
extern "C" int func_005395E0(double a, double b);
extern "C" int func_001E6A50(void* p);
extern "C" int func_001DBE00(void* p, void* self);
extern "C" void func_001778F0(void* self);
extern f32 D_00872EC0;
extern "C" void func_001B5740(void* self) {
    UnkVirt_001B5740* p = func_00164070();
    int k;
    f32 f;
    f32 lim;
    if (func_00167510(p->p114, &k, &f, 0xE2)) lim = f * func_00167660(k);
    else lim = D_00872EC0;
    if (func_00164080(self) > lim) func_001856E0(p, 0x1B);
    if (func_005395E0(func_00688688(func_00164080(self)), 0.082)) {
        if (func_001E6A50(p)) {
            if (func_001DBE00(p, self)) return;
        } else {
            if (p->v20(self)) return;
        }
    }
    func_001778F0(self);
}
