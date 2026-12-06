#include "common.h"
extern "C" void CVectorSq_Construct(void* o);
extern "C" f32 func_00317400(void* o);
extern "C" f32 func_00317410(void* o);
extern "C" void func_00317430(void* o, f32 v);
extern "C" void func_00317440(void* o, f32 v);
extern "C" void func_00317450(void* o, f32 v);
extern "C" void CVectorSq_Construct2(void* d, void* o);
extern "C" void CVectorSq_Destruct(void* o, int f);
struct S { char p[0x4C]; f32* q; };
extern "C" int func_002B9750(void* d, S* s) {
    char o[0x8];
    CVectorSq_Construct(o);
    f32 h = s->q[1];
    func_00317430(o, h / 2.0f + func_00317400((char*)s->q + 0x24) * h / 2.0f);
    h = s->q[2];
    func_00317440(o, h / 2.0f + func_00317410((char*)s->q + 0x24) * h / 2.0f);
    func_00317450(o, 0.0f);
    CVectorSq_Construct2(d, o);
    CVectorSq_Destruct(o, -1);
    return 0;
}
