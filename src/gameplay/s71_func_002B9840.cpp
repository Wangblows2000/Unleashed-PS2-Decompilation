#include "common.h"
extern "C" void CVectorSq_Construct2(void* o);
extern "C" f32 func_00317400(void* o);
extern "C" f32 func_00317410(void* o);
extern "C" void func_00317430(void* o, f32 v);
extern "C" void func_00317440(void* o, f32 v);
extern "C" void func_002B88F0(void* a, void* o);
extern "C" void CVectorSq_Destruct(void* o, int f);
struct S { char p[0x4C]; f32* q; };
extern "C" void func_002B9840(S* s) {
    char o[0x8];
    CVectorSq_Construct2(o);
    f32 h = s->q[1] / 2.0f;
    func_00317430(o, (func_00317400(o) - h) / h);
    h = s->q[2] / 2.0f;
    func_00317440(o, (func_00317410(o) - h) / h);
    func_002B88F0(s->q, o);
    CVectorSq_Destruct(o, -1);
}
