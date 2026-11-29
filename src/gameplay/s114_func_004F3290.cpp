#include "common.h"
extern "C" int func_00216E60(void*);
extern "C" void func_00218430(void*);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void*, f32, f32, f32);
extern f32 D_00870064;
struct E { char b[0x18]; };
class V { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
class O {
public:
    char pad[0x4C]; E* arr; int n; V* obj;
};
extern "C" void func_004F3290(O* o) {
    if (o->arr) {
        int i = 0;
        goto test;
    body:
        {
            E* p = &o->arr[i];
            if (func_00216E60(p)) {
                func_00218430(p);
                func_002184A0(p, 1.17549435e-38f, D_00870064, func_0067B168());
            }
        }
        i++;
    test:
        if (i < o->n) goto body;
    }
    if (o->obj) o->obj->v1();
}
