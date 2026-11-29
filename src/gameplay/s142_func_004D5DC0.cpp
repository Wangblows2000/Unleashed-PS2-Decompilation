#include "common.h"
struct V3 { f32 x, y, z; };
struct T { V3 a, b, c; int i; f32 d, e, f, g, h, j, k; };
class UnkVirt_004D5DC0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
extern char*** D_00872D68;
extern UnkVirt_004D5DC0* D_00872CAC;
extern "C" void func_000F6240(void*, f32, f32);
extern "C" void func_000F60E0(void*);
extern "C" void func_000D9510(void*);
extern "C" void func_004D5DC0(char* a2) {
    if (*(u8*)(a2 + 0x468)) {
        if (*(u8*)(a2 + 0x4BA)) {
            char** v = *D_00872D68;
            char* obj = v ? *v : 0;
            if (obj) {
                T t = *(T*)(a2 + 0x46C);
                *(T*)(obj + 0x14C) = t;
                func_000F6240(obj, *(f32*)(a2 + 0x4B4), *(f32*)(a2 + 0x4B0));
                func_000F60E0(obj);
                func_000D9510(D_00872CAC->v7());
            }
        }
    }
}
